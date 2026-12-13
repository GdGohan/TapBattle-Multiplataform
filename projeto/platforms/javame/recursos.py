#!/usr/bin/env python3
"""Gera os desenhos, golpes e sons da versao JavaME a partir dos arquivos do jogo. Chamado pelo montar.py.
Cada personagem vira uma folha PNG (cN.png) e uma lista de shorts (cN): poses e quadros dos golpes do .dac original."""
import io, os, struct, subprocess, sys, tempfile
from PIL import Image, ImageChops, ImageDraw, ImageFont
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'Tools'))
import tcb_char as tc

CORES = 32
# golpe do Fight.java -> ANO do jogo. A ordem e a das constantes do Fight.java
GOLPES = (0, 2, 5, 84, 20, 21, 24, 25, 14, 13, 30, 32, 31, 33, 36, 40, 51, 6)
SONS = {'hit': 3, 'forte': 4, 'boom': 6, 'raio': 7, 'ki': 13, 'dash': 15, 'menu': 0}


def is_texture(tag, data):
    if tag.strip(b'\0') in (b'png', b'web'):
        return True
    return data[:8] == b'\x89PNG\r\n\x1a\n' or data[:4] == b'GIF8' or (data[:4] == b'RIFF' and data[8:12] == b'WEBP')
    
    
class Pac:
    def __init__(self, path, unit=2):                           # unit: pixels de textura por pixel do jogo
        self.unit = unit
        with open(path, 'rb') as f:
            ents = tc.read_pac(f.read())
        get = lambda k: [d for t, d in ents if t.strip(b'\0') == k]
        self.tex = [Image.open(io.BytesIO(d)).convert('RGBA') for t, d in ents if is_texture(t, d)]
        self.raw_cnv, self.dac = (get(b'cnv') or [b''])[0], get(b'dac')
        self.cnv, self.bin = tc.read_cnv(self.raw_cnv), (get(b'bin') or [None])[0]

    def spr(self, i):
        t, x, y, w, h = self.cnv[i]
        u = self.unit
        return self.tex[t].crop((x * u, y * u, (x + w) * u, (y + h) * u))


def hard(im, glow=False):
    """Celular antigo nao tem meia transparencia: o pixel aparece ou nao. glow: o preto em volta da energia some."""
    im = im.copy()
    a = im.getchannel('A').point(lambda v: 255 if v > 110 else 0)
    if glow:
        a.paste(0, mask=im.convert('RGB').convert('HSV').getchannel('V').point(lambda v: 255 if v < 120 else 0))
    im.putalpha(a)
    return im


def shrink(im, k):
    return im.resize((max(1, round(im.width * k)), max(1, round(im.height * k))), Image.LANCZOS)


def save(im, path, cores, opaque=False):
    rgb = im.convert('RGB')
    if opaque:
        rgb.quantize(cores, method=Image.MEDIANCUT, kmeans=4, dither=Image.NONE).save(path, optimize=True)
        return
    # a cor dos pixels invisiveis nao deve gastar a paleta
    a = im.getchannel('A')
    seen = im.getcolors(1 << 24)
    solid = Image.new('RGB', im.size, max((c for c in seen if c[1][3]), key=lambda c: c[0])[1][:3])
    solid.paste(rgb, mask=a)
    q = solid.quantize(cores - 1, method=Image.MEDIANCUT, kmeans=4, dither=Image.NONE)
    pal = q.getpalette()[:3 * (cores - 1)]
    idx = Image.frombytes('P', q.size, bytes(v + 1 for v in q.tobytes()))
    idx.paste(0, mask=a.point(lambda v: 0 if v else 255))
    idx.putpalette([255, 0, 255] + pal)
    idx.save(path, optimize=True, transparency=0)


def sheet(ims, width=256):
    """[imagem] -> folha e posicoes"""
    width = max([width] + [i.width for i in ims])
    pos, x, y, h = [None] * len(ims), 0, 0, 0
    for i in sorted(range(len(ims)), key=lambda i: -ims[i].height):
        if x + ims[i].width > width:
            x, y, h = 0, y + h, 0
        pos[i] = (x, y)
        x, h = x + ims[i].width, max(h, ims[i].height)
    out = Image.new('RGBA', (width, y + h))
    for im, p in zip(ims, pos):
        out.paste(im, p)
    return out, pos


def shorts(path, d):
    with open(path, 'wb') as f:
        f.write(struct.pack('>%dh' % len(d), *d))


def rects(ims, pos, orig=None):
    d = [len(ims)]
    for i, (im, q) in enumerate(zip(ims, pos)):
        d += [q[0], q[1], im.width, im.height] + list(orig[i] if orig else (0, 0))
    return d


def fighter(path, out, n, k):
    """Devolve o rosto, para a tela de escolha."""
    p = Pac(path)
    # Personagens de mods (ex.: GodChapter) também podem trazer TIME/SE
    # expandidos; este leitor só extrai a pose/duração para os recursos JavaME.
    acts, h4 = tc.read_dac(p.dac[0], allow_expanded=True), tc.read_table(p.bin, 4)
    ims, orig, seen = [], [], {}

    def add(im, ox, oy):                                        # ox, oy: canto da imagem em pixels de textura, a partir dos pes
        bb = im.getbbox()
        if not bb:
            return -1
        ims.append(hard(shrink(im.crop(bb), k / 2)))
        orig.append((round((ox + bb[0]) * k / 2), round((oy + bb[1]) * k / 2)))
        return len(ims) - 1

    def pose(act, i):
        """Monta o corpo como o jogo: pernas e cabelo sao pecas ligadas, com posicao, giro, espelho e ordem proprios."""
        parts = [(act.prio or 0, 1, 0, 0, act.frames[i], 0, 0)]
        for n, (x, y, w) in enumerate(act.links or []):
            a = acts[w & 0xfff] if (w & 0xfff) < len(acts) else None
            if a and (w & 0x8000 or not w & 0xf000 and not any(f.raz for f in a.frames)):      # 0x8000: anda junto com o corpo
                parts.append((a.prio or 0, -n, x, y, a.frames[min(i, len(a.frames) - 1)], 0, 0))
        for h in act.frames[i].hits or []:                                                      # cabelo do SSJ3, rabo, asas e capa: animacao = tipo do ponto + 130
            a = acts[h[0] + 130] if 66 < h[0] < len(acts) - 130 else None
            if a and (a.prio or 0) >= (1 if a.frames[0].raz else -1):
                parts.append((a.prio or 0, -20, 0, 0, a.frames[0], h[1], h[2]))          # gira em torno do ponto, nao dos pes
        parts.sort(key=lambda q: (-q[0], q[1]))
        parts = [(x, y, f.img, f.mid, (f.raz or (0,))[0], (f.wflag or 0) & 16, px, py) for _, _, x, y, f, px, py in parts
                 if f.mid and 0 <= f.img < len(p.cnv) and (not f.raz or f.raz[1:] == (0, 100, 100))]         # com brilho ou zoom: efeito, nao corpo
        if act.frames[i].img < 0 or not parts:
            return -1
        key = tuple(parts)
        if key not in seen:
            c = Image.new('RGBA', (1000, 900))
            for x, y, img, mid, rot, flip, px, py in parts:
                l = Image.new('RGBA', c.size)
                l.paste(p.spr(img), (500 + (x + mid[0]) * 2, 600 + (y + mid[1]) * 2))
                if rot:
                    l = l.rotate(-rot, Image.BICUBIC, center=(500, 600))
                if flip:
                    l = l.transpose(Image.FLIP_LEFT_RIGHT)
                c.alpha_composite(ImageChops.offset(l, px * 2, py * 2))
            seen[key] = add(c, -500, -600)
        return seen[key]

    table, body = [], []
    for g in GOLPES:
        act = acts[g] or acts[30]
        table.append(len(body))
        body.append(0)
        last = 0
        for i, f in enumerate(act.frames[:40]):
            q = pose(act, i)
            last = q if q >= 0 else last
            mv = [0, 0, 0, 0]
            if f.move:
                o = 1
                for b in range(4):
                    if f.move[0] >> b & 1:
                        mv[b] = max(-32768, min(32767, struct.unpack_from('<i', f.move, o)[0] >> 8))
                        o += 4
            hit = next((h[1:] for h in f.hits or [] if h[0] == 2), None)
            spawn = next((h[1:3] for h in f.hits or [] if h[0] == 0), None)
            body += [last, max(1, f.time or 1)] + mv + [int((f.wflag or 0) & 64 > 0) | bool(hit) << 1 | bool(spawn) << 2]
            body += list(hit or (0, 0, 0, 0)) + list(spawn or (0, 0))
            body[table[-1]] += 1
    # as tres ultimas imagens: energia comum, energia do golpe final e rosto
    for row in (0, 11):
        a = acts[h4[row][2]] if 0 < h4[row][2] < len(acts) else None
        f = next((f for f in a.frames if 0 <= f.img < len(p.cnv)), None) if a else None
        im = hard(p.spr(f.img if f else 33), True)
        if not im.getbbox():
            im = p.spr(33)
        add(im, -im.width // 2, -im.height // 2)
    f = next(f for f in acts[76].frames if f.img >= 0)
    face = p.spr(f.img)
    face = face.crop(face.getbbox())
    ims.append(hard(shrink(face, 60 * k / max(face.size))))
    orig.append((0, 0))
    img, pos = sheet(ims)
    save(img, os.path.join(out, 'c%d.png' % n), CORES)
    at = struct.unpack_from('<I', p.bin, 2 + 8 * 3)[0]
    shorts(os.path.join(out, 'c%d' % n), rects(ims, pos, orig) + [p.bin[at + 12] or 100, len(table)] + table + [len(body)] + body)
    return ims[-1]


def stage(path, k):
    p = Pac(path)
    # O cenário pode trazer DACs do Dump com TIME/SE expandidos (rodapé tfm\x02).
    # Aqui só precisamos das posições dos quadros; permitir leitura expandida não
    # altera o writer usado pelo conversor Mugen, que continua recusando esse formato.
    x, acts = p.raw_cnv, tc.read_dac(p.dac[0], allow_expanded=True)
    off = struct.unpack_from('<4H', x, 4)
    im = Image.new('RGBA', (672, 432))
    for n in (2, 1, 0):                                         # mapas de blocos de 32x32, com 96 por linha
        top = acts[n].frames[0].mid[1] + 333
        tiles = struct.unpack_from('<%dH' % ((off[n + 1] - off[n]) * 2 - 4), x, 12 + off[n] * 4 + 6)
        for i, t in enumerate(tiles):
            if t and 21 <= i % 96 < 42:
                b = p.tex[min(len(p.tex) - 1, t >> 8)].crop((t % 16 * 32, t // 16 % 16 * 32, t % 16 * 32 + 32, t // 16 % 16 * 32 + 32))
                im.alpha_composite(b, ((i % 96 - 21) * 32, max(0, top + i // 96 * 32)))
    im = im.crop((0, 3, 672, 412))                              # abaixo disso o chao acaba
    return shrink(im, k)


def misc(assets, font, out, k, bg, faces):
    e = Pac(os.path.join(assets, 'effect.pac'), 1)
    ims = [hard(shrink(e.spr(i), k * z / 2), i in (0, 3)) for i, z in
           ((0, .6), (3, .8), (15, 1.3), (110, 1), (112, 1.2), (113, 1.2), (111, 1), (87, 1), (88, 1), (89, 1), (90, 1.2))]
    img, pos = sheet(ims)
    save(img, os.path.join(out, 'fx.png'), 48)
    shorts(os.path.join(out, 'fx'), rects(ims, pos))
    img, pos = sheet(faces)
    save(img, os.path.join(out, 'f.png'), 64)
    shorts(os.path.join(out, 'f'), rects(faces, pos))
    t = Pac(os.path.join(assets, 'select0.pac')).tex[1]
    t = t.crop(t.getbbox())
    W = round(350 * k)
    t = shrink(t, W * .62 / t.width)
    f = ImageFont.truetype(font, round(50 * k)) if font else ImageFont.load_default()
    o = Image.new('RGBA', (W, t.height + round(34 * k)))
    o.alpha_composite(t, ((W - t.width) // 2, 0))
    ImageDraw.Draw(o).text((W // 2, o.height - round(6 * k)), 'TAP BATTLE', font=f, anchor='mb', fill=(255, 208, 0), stroke_width=max(1, round(5 * k)),
                           stroke_fill=(160, 20, 0))
    save(hard(o), os.path.join(out, 'title.png'), 64)
    icon = bg.resize((48, 48)).convert('RGBA')
    icon.alpha_composite(shrink(t, 48 / t.width), (0, 2))
    icon.convert('RGB').quantize(64).save(os.path.join(out, 'icon.png'), optimize=True)


C_SOM = '''#include "stb_vorbis.c"
int main(int c, char **v) { short *o; int ch, r, n = stb_vorbis_decode_filename(v[1], &ch, &r, &o); if (n <= 0) return 1;
 FILE *f = fopen(v[2], "wb"); int m = (int)((long long)n * 8000 / r), lim = atoi(v[3]); if (m > lim) m = lim;
 unsigned h[11] = { 0x46464952, 36 + m, 0x45564157, 0x20746d66, 16, 0x00010001, 8000, 8000, 0x00080001, 0x61746164, m }; fwrite(h, 1, 44, f);
 for (int i = 0; i < m; i++) { int a = (int)((long long)i * r / 8000), b = (int)((long long)(i + 1) * r / 8000), s = 0; for (int j = a; j < b; j++) s += o[j * ch];
  s /= (b - a ? b - a : 1); if (i > m - 400) s = s * (m - i) / 400; fputc(128 + (s >> 8), f); }
 fclose(f); return 0; }'''


def sounds(assets, out, gcc):
    """WAV de 8 kHz. Precisa de um gcc (o de toolchain/w64devkit serve); sem ele o jogo fica mudo."""
    tp = os.path.join(HERE, '..', '..', 'PSP', 'android_psp_compat', 'third_party')
    env = dict(os.environ, PATH=os.path.dirname(gcc) + os.pathsep + os.environ.get('PATH', ''))
    with tempfile.TemporaryDirectory() as t:
        c, exe = os.path.join(t, 's.c'), os.path.join(t, 's.exe')
        with open(c, 'w') as f:
            f.write(C_SOM)
        subprocess.run([gcc, '-O1', '-w', '-I', tp, c, '-o', exe, '-lm'], check=True, env=env)
        for name, n in SONS.items():
            # Mesma ordem do SoundEffect.java: se_003.ogg (3 digitos) e, se faltar, se_03.ogg (2 digitos)
            cands = [os.path.join(assets, fmt % n + '.ogg') for fmt in ('se_%03d', 'se_%02d', 'se_%d')]
            src = next((p for p in cands if os.path.isfile(p)), cands[0])
            dst = os.path.join(out, name + '.wav')
            if not os.path.isfile(src):                         # o Screen.java aceita som ausente (fica mudo so esse efeito)
                print('AVISO: se_%03d.ogg / se_%02d.ogg nao existem; som "%s" ignorado' % (n, n, name), file=sys.stderr)
                continue
            r = subprocess.run([exe, src, dst, '12000' if name == 'raio' else '5000'])
            if r.returncode != 0:
                print('AVISO: %s nao decodificou (%d bytes); som "%s" ignorado'
                      % (os.path.basename(src), os.path.getsize(src), name), file=sys.stderr)
                if os.path.exists(dst):
                    os.remove(dst)


def music(assets, gcc, songs):
    """Musicas {numero: saida .mid}, transcritas por musica.c."""
    tp = os.path.join(HERE, '..', '..', 'PSP', 'android_psp_compat', 'third_party')
    env = dict(os.environ, PATH=os.path.dirname(gcc) + os.pathsep + os.environ.get('PATH', ''))
    with tempfile.TemporaryDirectory() as t:
        exe = os.path.join(t, 'm.exe')
        subprocess.run([gcc, '-O2', '-w', '-I', tp, os.path.join(HERE, 'musica.c'), '-o', exe, '-lm'], check=True, env=env)
        for n, out in songs.items():
            f = os.path.join(assets, 'bgm_%02d.ogg' % n)
            if os.path.exists(f):
                subprocess.run([exe, f, out], check=True, stderr=subprocess.DEVNULL)


def generate(assets, out, width, chars, font, gcc):
    os.makedirs(out, exist_ok=True)
    k = width / 350                                             # 350 pixels do jogo na largura da tela
    bg = stage(os.path.join(assets, 'back00.pac'), k)
    save(bg, os.path.join(out, 'st.png'), 64, True)
    faces, kept = [], []
    for n in chars:
        path = os.path.join(assets, 'char%02d.pac' % n)
        if not os.path.isfile(path):
            print('AVISO: %s nao existe; lutador %d ignorado' % (os.path.basename(path), n), file=sys.stderr)
            continue
        try:
            faces.append(fighter(path, out, len(kept), k))
            kept.append(n)
        except Exception as e:                                  # um personagem com dado fora do padrao nao derruba o resto do elenco
            print('AVISO: %s ignorado (%s: %s)' % (os.path.basename(path), type(e).__name__, e), file=sys.stderr)
    if not kept:
        raise SystemExit('Nenhum lutador pode ser convertido')
    misc(assets, font, out, k, bg, faces)
    with open(os.path.join(out, 'g'), 'wb') as f:
        f.write(struct.pack('>3h', round(k * 256), round(365 * k), len(kept)) + bytes(kept))
    if gcc:
        if width > 128:                                         # celulares de 128 pontos: so a musica, por espaco
            sounds(assets, out, gcc)
        music(assets, gcc, {3: os.path.join(out, 'luta.mid')})
