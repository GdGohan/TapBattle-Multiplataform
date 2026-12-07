#!/usr/bin/env python3
"""tcb_convert_assets.py - pre-converte as texturas dos .pac para o formato PTXC (recortado + paleta de 8 bits).

    tcb_convert_assets.py ASSETS_IN ASSETS_OUT [--profile psp|lowmem|web|pc] [--jobs N] [--keep GLOB ...] [--opaque] [--verify]

Por que: no PSP, HTML5, consoles e celulares o jogo quantizava cada textura (recorte + median-cut para 256 cores) em TEMPO DE
EXECUCAO, a cada carga: lento e com pico de RAM (PNG descomprimido + copia). Aqui isso roda uma vez, no CI/PC, e o runtime so
descomprime os indices (zlib) e sobe a textura. O resultado e o mesmo que o runtime produziria (mesma chave 4444, mesmo recorte).

PC (Windows/Linux/macOS) NAO precisa: tem CPU/RAM de sobra e o PNG original e sem perda. Use --profile pc (ou simplesmente nao
converta) para copiar os assets sem mexer.

O que converte: entradas "png" de cada .pac que sejam PNG comum (nao APNG), <= 512x512, com transparencia (>=10% dos pixels)
e area recortada >= o minimo do perfil (psp/web: 128x128; lowmem: 32x32). Com --spr (padrao no lowmem) tambem as
texturas dentro das secoes spr (sprites de demos/cartas). Com --opaque tambem converte imagens opacas grandes
(fundos), com a perda de 4 bits por canal que o PSP ja tem. O resto (gif, apng, jpg, mp4, cnv/dac/spr/bin, pacs zip/criptografados)
passa intacto. Rodar de novo sobre a saida e idempotente (PTXC e deixado como esta).

Formato PTXC v1 (little-endian):
  0  "PTXC"  4 u8 versao(=1)  5 u8 flags(0)  6 u16 w  8 u16 h  (tamanho ORIGINAL da imagem)
  10 u16 x0  12 u16 y0  14 u16 cw  16 u16 ch  (caixa recortada, dentro da original)
  18 u16 pw  20 u16 ph  (tamanho potencia de 2 >= 8 da textura guardada: cw x ch cabe em pw x ph)
  22 u16 nclut (1..256)  24 nclut x u32 ABGR8888 com alfa pre-multiplicado (entrada 0 = transparente)
  u32 zlen  zlib(pw*ph bytes de indice, linha a linha; fora de cw x ch = 0)
"""
import argparse
import concurrent.futures as cf
import fnmatch
import os
import shutil
import struct
import sys
import zlib

from PIL import Image

PROFILES = {            # minimo de pixels (da textura guardada) para virar CLUT8
    'psp': 128 * 128, 'web': 128 * 128, 'lowmem': 32 * 32, 'pc': None,
}
MAGIC = b'PTXC'


def pow2_min8(v):
    p = 8
    while p < v:
        p <<= 1
    return p


# ---------------------------------------------------------------- quantizacao (mesma do runtime: median-cut sobre RGBA4444)
def key4444(r, g, b, a):
    """Cor com alfa ja pre-multiplicado (8 bits) -> chave a<<12|b<<8|g<<4|r (4 bits por canal)."""
    return ((a >> 4) << 12) | ((b >> 4) << 8) | ((g >> 4) << 4) | (r >> 4)


def quantize(colors):
    """colors: {chave4444: contagem} (sem a chave de alfa 0). Devolve (paleta ABGR, {chave: indice}), indice 0 = transparente."""
    keys = sorted(colors)
    lut, clut = {}, [0]
    if len(keys) <= 255:
        for k in keys:
            lut[k] = len(clut)
            clut.append(unpack_key(k, 17))
        return clut, lut
    cols = [(k, colors[k]) for k in keys]
    boxes = [cols]
    while len(boxes) < 255:
        best, bscore, bch = -1, 0, 0
        for bi, b in enumerate(boxes):
            if len(b) < 2:
                continue
            for ch in range(4):
                vals = [(k >> (ch * 4)) & 15 for k, _ in b]
                sc = (max(vals) - min(vals)) * 1024 + min(len(b), 1023)
                if sc > bscore:
                    best, bscore, bch = bi, sc, ch
        if best < 0:
            break
        b = sorted(boxes[best], key=lambda kc: (kc[0] >> (bch * 4)) & 15)
        tot = sum(c for _, c in b)
        acc, cut = 0, 1
        for i in range(len(b) - 1):
            acc += b[i][1]
            cut = i + 1
            if acc * 2 >= tot:
                break
        boxes[best] = b[:cut]
        boxes.append(b[cut:])
    for b in boxes:
        tot = sum(c for _, c in b)
        v = [0, 0, 0, 0]
        for k, c in b:
            for ch in range(4):
                v[ch] += ((k >> (ch * 4)) & 15) * c
        v = [(x + tot // 2) // tot for x in v]
        if v[3] == 0:
            v[3] = 1                                   # so o indice 0 e totalmente transparente
        idx = len(clut)
        clut.append((v[3] * 17) << 24 | (v[2] * 17) << 16 | (v[1] * 17) << 8 | v[0] * 17)
        for k, _ in b:
            lut[k] = idx
    return clut, lut


def unpack_key(k, m):
    r, g, b, a = k & 15, (k >> 4) & 15, (k >> 8) & 15, (k >> 12) & 15
    return (a * m) << 24 | (b * m) << 16 | (g * m) << 8 | r * m


# ---------------------------------------------------------------- imagem -> PTXC
def encode_png(data, min_pixels, opaque):
    """data = bytes de um PNG. Devolve bytes PTXC ou None (deixa como esta)."""
    import io
    try:
        im = Image.open(io.BytesIO(data))
        if getattr(im, 'is_animated', False) and im.n_frames > 1:
            return None                                # APNG
        im = im.convert('RGBA')
    except Exception:
        return None
    w, h = im.size
    if w > 512 or h > 512 or w < 1 or h < 1:
        return None
    bbox = im.getchannel('A').point(lambda v: 255 if v else 0).getbbox()
    if bbox is None:
        return None
    x0, y0, x1, y1 = bbox[0], bbox[1], bbox[2] - 1, bbox[3] - 1      # x1/y1 inclusivos
    if x0 > 0: x0 -= 1
    if y0 > 0: y0 -= 1
    if x1 < w - 1: x1 += 1
    if y1 < h - 1: y1 += 1
    cw, ch = x1 - x0 + 1, y1 - y0 + 1
    pw, ph = pow2_min8(cw), pow2_min8(ch)
    opw, oph = pow2_min8(w), pow2_min8(h)
    if pw * ph >= opw * oph:                          # recorte nao compensa: usa a imagem inteira
        pw, ph, x0, y0, cw, ch = opw, oph, 0, 0, w, h
    alpha = im.getchannel('A')
    nclear = alpha.histogram()[0]
    transparent = nclear * 10 >= w * h                # igual ao runtime: >=10% de pixels com alfa 0
    if pw * ph < min_pixels or not (transparent or opaque):
        return None
    crop = im.crop((x0, y0, x0 + cw, y0 + ch))
    # cores unicas (com contagem) -> chaves 4444 pre-multiplicadas
    hist = {}
    cmap = {}
    for cnt, orig in crop.getcolors(cw * ch):
        r, g, b, a = orig
        if a:
            if a != 255:
                r, g, b = (r * a + 127) // 255, (g * a + 127) // 255, (b * a + 127) // 255
            k = key4444(r, g, b, a)
            cmap[orig] = k
            hist[k] = hist.get(k, 0) + cnt
        else:
            cmap[orig] = 0
    clut, lut = quantize({k: c for k, c in hist.items() if k >> 12})
    out = bytearray(pw * ph)
    pix = list(crop.getdata())
    cache = {}
    for y in range(ch):
        row = y * pw
        for x in range(cw):
            p = pix[y * cw + x]
            v = cache.get(p)
            if v is None:
                k = cmap[p]
                v = lut[k] if (k >> 12) else 0
                cache[p] = v
            out[row + x] = v
    z = zlib.compress(bytes(out), 9)
    hdr = MAGIC + struct.pack('<BBHHHHHHHHH', 1, 0, w, h, x0, y0, cw, ch, pw, ph, len(clut))
    return hdr + struct.pack('<%dI' % len(clut), *clut) + struct.pack('<I', len(z)) + z


def decode_ptxc(d):
    """PTXC -> (Image RGBA com o tamanho ORIGINAL, alfa nao pre-multiplicado aproximado). Para verificar/visualizar."""
    assert d[:4] == MAGIC
    ver, fl, w, h, x0, y0, cw, ch, pw, ph, n = struct.unpack_from('<BBHHHHHHHHH', d, 4)
    clut = struct.unpack_from('<%dI' % n, d, 24)
    zl, = struct.unpack_from('<I', d, 24 + 4 * n)
    idx = zlib.decompress(d[28 + 4 * n:28 + 4 * n + zl])
    im = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    px = im.load()
    for y in range(ch):
        for x in range(cw):
            c = clut[idx[y * pw + x]]
            a, b, g, r = c >> 24, (c >> 16) & 255, (c >> 8) & 255, c & 255
            if a:
                r, g, b = min(255, r * 255 // a), min(255, g * 255 // a), min(255, b * 255 // a)
            px[x0 + x, y0 + y] = (r, g, b, a)
    return im


# ---------------------------------------------------------------- .pac
def pac_entries(d):
    if len(d) < 2 or d[:2] == b'PK' or d[:7] == b'gdgohan':
        return None
    n = struct.unpack_from('<H', d, 0)[0]
    if n == 0 or 2 + n * 16 > len(d):
        return None
    base = (n << 4) + 2
    ents = []
    for i in range(n):
        off, size = struct.unpack_from('<II', d, 2 + i * 16)
        tag = d[2 + i * 16 + 8:2 + i * 16 + 16]
        if base + off + size > len(d):
            return None
        ents.append((tag, d[base + off:base + off + size]))
    return ents


def build_pac(ents):
    n = len(ents)
    head = bytearray(struct.pack('<H', n))
    body = bytearray()
    for tag, data in ents:
        head += struct.pack('<II', len(body), len(data)) + tag
        body += data
    return bytes(head + body)


def convert_entries(src, ents, min_pixels, opaque, verify, spr, stats, errs):
    """Converte as entradas png de uma lista (pac ou secao spr). Devolve (nova lista, mudou?)."""
    out, changed = [], False
    for tag, data in ents:
        if tag[:3] == b'png' and data[:4] == b'\x89PNG':
            e = encode_png(data, min_pixels, opaque)
            if e is not None:
                if verify:
                    errs += verify_one(src, data, e)
                out.append((tag, e)); changed = True; stats[0] += 1
                continue
            stats[1] += 1
        elif spr and tag[:3] == b'spr':
            # secao de sprite (mesma tabela do .pac): as texturas dela (ate 512x512 RGBA) sao o maior pico de RAM no NDS/DSi.
            # O runtime aceita PTXC aqui porque a etiqueta continua "png" (GameData_isTextureEntry -> loadTexture__3).
            inner = pac_entries(data)
            if inner is not None:
                sub, ch = convert_entries(src, inner, min_pixels, opaque, verify, False, stats, errs)
                if ch:
                    out.append((tag, build_pac(sub))); changed = True
                    continue
        out.append((tag, data))
    return out, changed


def convert_pac(args):
    src, dst, min_pixels, opaque, verify = args[:5]
    spr = args[5] if len(args) > 5 else False
    d = open(src, 'rb').read()
    ents = pac_entries(d)
    stats = [0, 0, len(d), len(d)]       # convertidas, mantidas, bytes antes, depois
    if ents is None:
        shutil.copyfile(src, dst)
        return src, stats, []
    errs = []
    out, changed = convert_entries(src, ents, min_pixels, opaque, verify, spr, stats, errs)
    if not changed:
        shutil.copyfile(src, dst)
        return src, stats, errs
    nd = build_pac(out)
    open(dst, 'wb').write(nd)
    stats[3] = len(nd)
    return src, stats, errs


def verify_one(name, png, ptxc):
    import io
    ref = Image.open(io.BytesIO(png)).convert('RGBA')
    got = decode_ptxc(ptxc)
    if ref.size != got.size:
        return ['%s: tamanho %s != %s' % (name, ref.size, got.size)]
    # compara cor visivel (alfa 4 bits e cor 4 bits => erro aceito ate ~34 por canal)
    worst = 0
    for (r1, g1, b1, a1), (r2, g2, b2, a2) in zip(ref.getdata(), got.getdata()):
        if a1 == 0 and a2 == 0:
            continue
        worst = max(worst, abs(a1 - a2), abs(r1 * a1 // 255 - r2 * a2 // 255), abs(g1 * a1 // 255 - g2 * a2 // 255), abs(b1 * a1 // 255 - b2 * a2 // 255))
    return ['%s: erro maximo %d' % (name, worst)] if worst > 80 else []


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src'); ap.add_argument('dst')
    ap.add_argument('--profile', choices=sorted(PROFILES), default='psp')
    ap.add_argument('--jobs', type=int, default=os.cpu_count() or 2)
    ap.add_argument('--keep', action='append', default=[], metavar='GLOB', help='.pac (nome) que NAO deve ser convertido (ex.: char*.pac para manter paletas por PNG)')
    ap.add_argument('--opaque', action='store_true', help='converte tambem imagens opacas grandes (fundos)')
    ap.add_argument('--verify', action='store_true', help='confere cada textura convertida contra o PNG original')
    ap.add_argument('--spr', action='store_true', help='converte tambem as texturas dentro das secoes spr (padrao no perfil lowmem)')
    a = ap.parse_args()
    src, dst = os.path.abspath(a.src), os.path.abspath(a.dst)
    if src == dst:
        sys.exit('ASSETS_OUT deve ser outra pasta')
    minpx = PROFILES[a.profile]
    jobs, copies = [], []
    for root, _, files in os.walk(src):
        rel = os.path.relpath(root, src)
        os.makedirs(os.path.join(dst, rel), exist_ok=True)
        for f in files:
            s, t = os.path.join(root, f), os.path.join(dst, rel, f)
            if minpx is not None and f.lower().endswith('.pac') and not any(fnmatch.fnmatch(f, g) for g in a.keep):
                jobs.append((s, t, minpx, a.opaque, a.verify, a.spr or a.profile == 'lowmem'))
            else:
                copies.append((s, t))
    for s, t in copies:
        shutil.copyfile(s, t)
    tot = [0, 0, 0, 0]
    errs = []
    with cf.ProcessPoolExecutor(max_workers=max(1, a.jobs)) as ex:
        for name, st, er in ex.map(convert_pac, jobs):
            for i in range(4):
                tot[i] += st[i]
            errs += er
            if st[0]:
                print('%-28s %4d texturas  %9d -> %9d bytes' % (os.path.relpath(name, src), st[0], st[2], st[3]))
    print('perfil %s: %d texturas convertidas, %d mantidas em PNG; pacs: %.1f MB -> %.1f MB' %
          (a.profile, tot[0], tot[1], tot[2] / 1e6, tot[3] / 1e6))
    for e in errs:
        print('AVISO', e)
    return 1 if errs else 0


if __name__ == '__main__':
    sys.exit(main())
