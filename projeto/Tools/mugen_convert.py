#!/usr/bin/env python3
"""mugen_convert.py - transforma um personagem de MUGEN 1.0/1.1 em charNN.pac / chardemoNN.pac / charf00NN.pac.

    mugen_convert.py PERSONAGEM.def SAIDA [--id NN] [--game PASTA_DO_JOGO] [--install] [--poses ARQUIVO] [--name NOME]

Cria SAIDA/highmem (PC, celular, Switch, Wii U: sprites ampliados, PNG) e SAIDA/lowmem (PSP, PS2, 3DS...: sprites no tamanho original, texturas em
paleta). A logica, os danos e os efeitos vem de um personagem do jogo (char00): o codigo de estados do MUGEN (.cns/.cmd) nao e executado.

--game     pasta com assets/char00.pac (padrao: a raiz do repositorio)
--poses    troca a animacao de um golpe: linhas "ANO = acao do .air", ex.: "51 = 3000". Lista dos ANO em base/assets/info/MUGEN.md
--install  copia a versao highmem para PASTA_DO_JOGO/files e registra o personagem na loja
"""
import argparse, io, os, re, shutil, sys, tempfile
from PIL import Image, ImageChops, ImageDraw, ImageFont
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tcb_char as tc
import mugen_read as mr
import mugen_moves as mm

# ------------------------------------------------------------------ modelo (char00)
EFFECT_IMG = {33, 34, 38, 42, 43, 65, 66}
BODY_IMG = {i for i in range(42)} - EFFECT_IMG | {75, 93}      # tronco (ou corpo inteiro): vira o sprite do MUGEN
LEG_IMG = {i for i in range(44, 71)} - EFFECT_IMG | {94}       # pernas: somem
BODY_TEX = 9                                                   # as texturas 0 a 8 so tem corpo
FEET = 4                                                       # chao, em pixels abaixo do centro do objeto
HEIGHT = 114                                                   # altura do lutador em pe, em pixels do jogo

# ANO refeitos com todos os quadros da acao (poses sem golpe)
LOOPS = {0: (0,), 1: (0,), 2: (100, 20), 3: (100, 20), 14: (190, 191, 181, 180, 0), 15: (180, 181, 182, 0), 16: (0,),
         84: (700, 0), 85: (700, 0), 86: (700, 0)}
# ANO de golpe: tempo, dano e movimento do jogo; o desenho segue a acao, com o acerto no mesmo momento
MOVES = {27: (220, 210, 200), 29: (200,), 30: (210, 200), 31: (230, 220, 200), 32: (200,), 33: (240, 230, 210), 34: (600, 610, 200),
         35: (240, 250, 220, 230), 36: (620, 250, 220), 37: (420, 410, 220), 38: (620, 610, 220), 39: (640, 630, 610, 220),
         40: (1000, 1001, 210), 41: (1000, 1001, 210), 43: (1000, 210), 44: (420, 410, 220), 45: (230, 220, 200), 46: (420, 250, 220),
         51: (3000, 1000), 57: (3000, 1000), 61: (1000, 210), 62: (1000, 210), 92: (3000, 1000), 260: (3000, 1000), 320: (3000, 1000),
         340: (1000, 210)}
# demais quadros: pela pose do tronco original -> (acoes em ordem de preferencia, posicao de 0 a 1 na acao)
POSES = {0: ((0,), 0), 1: ((0,), .3), 2: ((0,), .6), 3: ((100, 20), .4), 4: ((47, 10, 0), 0), 5: ((10, 0), .9), 6: ((41, 40, 0), .5),
         7: ((43, 42, 41, 0), .5), 8: ((44, 41, 0), .9), 9: ((0,), 0), 10: ((0,), .5), 11: ((0,), 0), 12: ((180, 181, 0), 1),
         13: ((5001, 5000), .9), 14: ((5030, 5050, 5000), .3), 15: ((5110, 5100, 5080), 0), 16: ((200, 0), .2), 17: ((200,), .1),
         18: ((200,), .5), 19: ((210, 200), .1), 20: ((210, 200), .5), 21: ((230, 220, 200), .1), 22: ((230, 220, 200), .5),
         23: ((240, 230), .5), 24: ((220, 210), .2), 25: ((220, 210), .6), 26: ((240, 420, 220), .2), 27: ((420, 240, 220), .5),
         28: ((1000, 210), .2), 29: ((1000, 210), .6), 30: ((1000, 210), .7), 31: ((1000, 210), .6), 32: ((420, 220), .6),
         35: ((3000, 1000), .6), 36: ((3000, 1000), .6), 37: ((3000, 1000), .7), 39: ((41, 40), .9), 40: ((1000, 210), .4),
         41: ((1000, 210), .5), 75: ((700, 0), .5), 93: ((700, 0), .6)}


# ------------------------------------------------------------------ imagens
def scale2x(idx, w, h):
    """Dobra o sprite sem borrar (EPX)."""
    W = w * 2
    out = bytearray(W * h * 2)
    for y in range(h):
        row, up, dn, o = y * w, max(0, y - 1) * w, min(h - 1, y + 1) * w, y * 2 * W
        for x in range(w):
            p = idx[row + x]
            a, d = idx[up + x], idx[dn + x]
            l, r = idx[row + max(0, x - 1)], idx[row + min(w - 1, x + 1)]
            e = [p, p, p, p]
            if a != d and l != r:
                e = [a if l == a else p, r if a == r else p, l if l == d else p, r if d == r else p]
            out[o + 2 * x], out[o + 2 * x + 1], out[o + W + 2 * x], out[o + W + 2 * x + 1] = e
    return bytes(out), W, h * 2


def to_image(sp, double=0):
    if sp.rgba is not None:
        return sp.rgba.resize((sp.w << double, sp.h << double), Image.LANCZOS) if double else sp.rgba
    idx, w, h = sp.idx, sp.w, sp.h
    for _ in range(double):
        idx, w, h = scale2x(idx, w, h)
    im = Image.frombytes('P', (w, h), idx)
    im.putpalette([c for rgb in sp.pal for c in rgb])
    out = im.convert('RGB').convert('RGBA')
    out.putalpha(Image.frombytes('L', (w, h), idx.translate(bytes([0] + [255] * 255))))
    return out


def png(im):
    b = io.BytesIO()
    im.save(b, 'PNG', optimize=True)
    return b.getvalue()


def fit(im, w, h, bottom=False, cover=False):
    """Encaixa a imagem num quadro transparente de w x h (cover: preenche e corta a sobra)."""
    im = im.crop(im.getbbox() or (0, 0, 1, 1))
    k = (max if cover else min)(w / im.width, h / im.height)
    im = im.resize((max(1, round(im.width * k)), max(1, round(im.height * k))), Image.LANCZOS if k < 1 else Image.BICUBIC)
    x = max(0, (im.width - w) // 2)
    im = im.crop((x, 0, x + min(w, im.width), min(h, im.height)))
    out = Image.new('RGBA', (w, h))
    out.alpha_composite(im, ((w - im.width) // 2, h - im.height if bottom else (h - im.height) // 2))
    return out


def label(w, h, txt, font, color):
    im = Image.new('RGBA', (w, h))
    for size in range(h - 6, 5, -1):
        f = ImageFont.truetype(font, size) if font else ImageFont.load_default()
        stroke = int(size > 14)
        bb = f.getbbox(txt, stroke_width=stroke)
        if not font or bb[2] - bb[0] <= w - 4:
            break
    ImageDraw.Draw(im).text(((w - bb[2] + bb[0]) // 2 - bb[0], (h - bb[3] + bb[1]) // 2 - bb[1]), txt, font=f, fill=color,
                            stroke_width=stroke, stroke_fill=(0, 0, 0, 255))
    return im


def pack(images, limit=512):
    """[imagem] -> ([(textura, x, y)], quantidade de texturas), em prateleiras."""
    pos, shelves, tex = [None] * len(images), [], 0
    for k in sorted(range(len(images)), key=lambda k: -images[k].height):
        w, h = images[k].width + 4, images[k].height + 4
        s = next((s for s in shelves if s[2] + w <= limit and h <= s[3]), None)
        if s is None:
            used = [sum(t[3] for t in shelves if t[0] == i) for i in range(tex)] + [0]
            t = next(i for i in range(tex + 1) if used[i] + h <= limit)
            tex = max(tex, t + 1)
            s = [t, used[t], 0, h]
            shelves.append(s)
        pos[k] = (s[0], s[2] + 2, s[1] + 2)
        s[2] += w
    return pos, tex


# ------------------------------------------------------------------ animacoes
class Builder:
    def __init__(self, air, sff, extra, double, max_frames):
        self.air, self.sff, self.extra, self.double, self.max_frames = air, sff, extra, double, max_frames
        self.images, self.index, self.info, self.cache = [], {}, [], {}
        sp = next((s for s in map(self.sprite, air[0]) if s), None)
        if not sp:
            raise SystemExit('a acao 0 (parado) nao tem sprites')
        bb = to_image(sp).getbbox()
        self.scale = HEIGHT / max(1, min(sp.ay, bb[3]) - bb[1])

    def sprite(self, f):
        k = (f[0], f[1])
        if k not in self.cache:
            self.cache[k] = self.sff.get(*k) if f[0] >= 0 and f[1] >= 0 else None
        return self.cache[k]

    def action(self, options):
        for a in tuple(options) + (0,):
            fr = [f for f in self.air.get(a, []) if self.sprite(f)]
            if fr:
                return fr

    def image(self, f):
        """Numero do desenho, posicao (x, y) e zoom no jogo."""
        key = (f[0], f[1], f[5])
        if key not in self.index:
            sp = self.sprite(f)
            im, k = to_image(sp, self.double), 1 << self.double
            bb = im.getbbox() or (0, 0, 2, 2)
            while bb[2] - bb[0] > 500 or bb[3] - bb[1] > 500:              # sprite gigante: reduz so ele
                im, k = im.resize((max(1, im.width // 2), max(1, im.height // 2)), Image.LANCZOS), k / 2
                bb = im.getbbox() or (0, 0, 2, 2)
            im = im.crop((bb[0], bb[1], bb[0] + (bb[2] - bb[0] + 1) // 2 * 2, bb[1] + (bb[3] - bb[1] + 1) // 2 * 2))
            x, y = bb[0] / k - sp.ax, bb[1] / k - sp.ay
            if 'H' in f[5]:
                im, x = im.transpose(Image.FLIP_LEFT_RIGHT), -x - im.width / k
            if 'V' in f[5]:
                im, y = im.transpose(Image.FLIP_TOP_BOTTOM), -y - im.height / k
            self.index[key] = len(self.images)
            self.images.append(im)
            self.info.append((x, y, k))
        n = self.index[key]
        x, y, k = self.info[n]
        return n, round((x + f[2]) * self.scale), round((y + f[3]) * self.scale) + FEET, round(200 * self.scale / k)

    def put(self, fr, src, old):
        n, x, y, z = self.image(src)
        fr.img = n + 10000                                                 # vira o numero definitivo em build_char
        fr.mid = (x, y - 11 if old in (14, 15) else y)                     # caido: o jogo ja usa o chao como centro
        rot, alpha, zx, zy = fr.raz or (0, 0, 100, 100)
        if old in (13, 14, 15):
            rot = 0                                                        # o sprite do MUGEN ja vem deitado ou girado
        fr.raz = (rot, alpha, zx * z // 100, zy * z // 100)
        return n

    def convert(self, acts, skip=()):
        legs = {i for i, a in enumerate(acts) if a and a.frames and not a.links and
                all((f.img in LEG_IMG or f.img == -1) and not f.hits for f in a.frames)}
        for ano, a in enumerate(acts):
            if not a or not a.frames or ano in skip:
                continue
            if a.links:                                                    # as pernas acompanham o quadro do tronco pelo indice
                a.links = [k for k in a.links if k[2] & 4095 not in legs] or None
            has_body = any(f.img in BODY_IMG for f in a.frames)
            table = LOOPS if ano in LOOPS else MOVES
            if has_body and (ano in self.extra or ano in table):
                src = self.action((self.extra[ano],) if ano in self.extra else table[ano])
                (self.loop if ano in LOOPS else self.move)(a, src)
            for f in a.frames:
                if f.img in BODY_IMG:
                    opts, at = POSES[f.img]
                    src = self.action(opts)
                    self.put(f, src[min(len(src) - 1, int(at * len(src)))], f.img)
                elif f.img in LEG_IMG:
                    f.img, f.mid, f.raz = -1, None, None

    def loop(self, a, src):
        old, step = a.frames, max(1, -(-len(src) // self.max_frames))
        use = src[::step]
        times = [max(1, sum(max(1, f[4]) for f in src[i:i + step])) for i in range(0, len(src), step)]
        if not (old[-1].wflag or 0) & 1:                                   # nao repete: mantem a duracao original
            k = sum(f.time or 1 for f in old) / sum(times)
            times = [max(1, round(t * k)) for t in times]
        a.frames = []
        for i, s in enumerate(use):
            f, o = tc.Frame(), old[min(i, len(old) - 1)]
            for name in tc.Frame.__slots__:
                setattr(f, name, getattr(o, name))
            f.time, f.raz = min(250, times[i]), None
            f.se = o.se if i < len(old) else None
            f.wflag = old[-1].wflag if i == len(use) - 1 else (old[0].wflag or 0) & ~3 or None
            self.put(f, s, -1)
            a.frames.append(f)

    def move(self, a, src):
        n, m = len(src), len(a.frames)
        hits = [i for i, f in enumerate(src) if f[6]]
        first, last = (hits[0], hits[-1]) if hits else (n // 2, max(n // 2, n * 2 // 3))
        act = [i for i, f in enumerate(a.frames) if any(h[0] in (0, 2) for h in f.hits or [])]
        s, e = (act[0], act[-1]) if act else (m // 2, m * 2 // 3)
        for i, f in enumerate(a.frames):
            if f.img in BODY_IMG:
                if i < s:
                    k = first * i // s
                elif i <= e:
                    k = first + (last - first + 1) * (i - s) // (e - s + 1)
                else:
                    k = last + (n - 1 - last) * (i - e) // (m - 1 - e)
                self.put(f, src[min(n - 1, k)], f.img)


# ------------------------------------------------------------------ montagem dos .pac
def build_char(pac, air, sff, sounds, snd, portrait, extra, low, moves, name):
    ents = tc.read_pac(pac)
    where = {g[:3]: i for i, (g, _) in reversed(list(enumerate(ents)))}
    cnv = tc.read_cnv(ents[where[b'cnv']][1])
    plans = [(0, 4, 5, n) for n in ((5, 4, 2), (4, 3, 1), (3, 2, 1), (3, 1, 0), (0, 0, 0))] if low else [
        (2, 10, 14, (12, 12, 5)), (1, 10, 14, (12, 12, 5)), (0, 10, 14, (12, 12, 5)), (0, 8, 10, (10, 8, 4)), (0, 8, 10, (8, 5, 2)), (0, 8, 8, (0, 0, 0))]
    for double, frames, per_move, count in plans:                          # o maior plano que cabe na memoria de texturas
        acts = tc.read_dac(ents[where[b'dac']][1])
        b = Builder(air, sff, extra, double, frames)
        chosen = [mv for mv in mm.pick(moves, *count) if any(b.sprite(f) for f in mv.frames)]
        fixed = mm.natives(chosen)
        b.convert(acts, fixed)
        ano, alias, bullets = {}, {}, {}
        for mv in chosen:
            ano[mv.n], alias[mv.n] = len(acts), {len(acts)}
            acts.append(mm.make_act(b, mv, per_move))
        for slot, mv in fixed.items():
            acts[slot] = mm.native_act(acts[ano[mv.n]], acts[slot], slot)
            alias[mv.n].add(slot)
        for mv in chosen:
            shot = mm.make_bullet(b, mv) if mv.bullet else None
            if shot:
                bullets[mv.n] = len(acts)
                acts.append(shot)
        pos, tex = pack(b.images)
        if tex <= (BODY_TEX if low else 16):
            break
    for a in acts:
        for f in (a.frames if a else []):
            if f.img >= 10000:
                f.img += len(cnv) - 10000
    pngs = [i for i, (g, _) in enumerate(ents) if g[:3] == b'png']
    sheets = [Image.new('RGBA', (512, 512)) for _ in range(tex)]
    for im, (t, x, y) in zip(b.images, pos):
        sheets[t].paste(im, (x, y))
        cnv.append((t if t < BODY_TEX else len(pngs) + t - BODY_TEX, x // 2, y // 2, im.width // 2, im.height // 2))
    for k in range(BODY_TEX):
        ents[pngs[k]] = (ents[pngs[k]][0], png(sheets[k] if k < tex else Image.new('RGBA', (8, 8))))
    for c in (42, 43):                                                     # rosto do placar e imagem do especial
        t, x, y, w, h = cnv[c]
        im = Image.open(io.BytesIO(ents[pngs[t]][1])).convert('RGBA')
        pic = fit(portrait, w * 2, h * 2, bottom=True, cover=c == 42)
        if c == 42:                                                        # a metade de baixo acompanha o circulo do placar
            mask = Image.new('L', pic.size)
            ImageDraw.Draw(mask).ellipse((0, 0, w * 2 - 1, h * 2 - 1), fill=255)
            mask.paste(255, (0, 0, w * 2, h))
            pic.putalpha(ImageChops.multiply(pic.getchannel('A'), mask))
        else:                                                              # na cena do supremo a borda direita some aos poucos
            row = Image.new('L', (w * 2, 1))
            row.putdata([min(255, (w * 2 - 1 - i) * 1020 // (w * 2)) for i in range(w * 2)])
            pic.putalpha(ImageChops.multiply(pic.getchannel('A'), row.resize(pic.size)))
        im.paste(pic, (x * 2, y * 2))
        ents[pngs[t]] = (ents[pngs[t]][0], png(im))
    ents[where[b'cnv']] = (ents[where[b'cnv']][0], tc.write_cnv(cnv))
    # o som N (80 + N) do jogo vira o som do estado do MUGEN ligado ao golpe que o usa
    wavs, done, table = [i for i, (g, _) in enumerate(ents) if g[:3] == b'wav'], set(), {**MOVES, **LOOPS}
    for num in sorted(table):
        for f in acts[num].frames if acts[num] else []:
            n = (f.se or 0) - 80
            if not 0 <= n < len(wavs) or n in done:
                continue
            for s in (extra[num],) if num in extra else table[num]:
                got = next((w for w in (mr.to_wav(snd[k]) for k in sounds.get(s, []) if k in snd) if w), None)
                if got:
                    ents[wavs[n]] = (ents[wavs[n]][0], got)
                    done.add(n)
                    break
    free = [n for n in range(len(wavs)) if n not in done]                  # os que sobraram servem aos golpes do MUGEN
    for mv in chosen:
        got = free and next((w for w in (mr.to_wav(snd[k]) for k in sounds.get(mv.n, []) if k in snd) if w), None)
        if got:
            n = free.pop(0)
            ents[wavs[n]] = (ents[wavs[n]][0], got)
            done.add(n)
            for k in alias[mv.n]:
                acts[k].frames[0].se = 80 + n
        else:
            for k in alias[mv.n]:
                acts[k].frames[0].se = None
    for n in free:                                                         # voz do personagem modelo
        ents[wavs[n]] = (ents[wavs[n]][0], mr.silence())
    rows, line = mm.attack_rows(tc.read_table(ents[where[b'bin']][1], 4), chosen, ano, bullets)
    ents[where[b'bin']] = (ents[where[b'bin']][0], tc.write_table(ents[where[b'bin']][1], 4, rows))
    ents[where[b'dac']] = (ents[where[b'dac']][0], tc.write_dac(acts))
    ents[len(pngs):len(pngs)] = [(b'png\0', png(s)) for s in sheets[BODY_TEX:]]
    ents = [e for e in ents if e[0] != b'\0\0\0\0']                        # copias das texturas originais, opcionais
    return tc.write_pac(ents), len(b.images), tex, 1 << double, len(done), mm.combos(chosen, ano, name, line, alias), len(chosen)


def redraw(pac, pictures):
    """Troca retangulos do cnv (aqui 1 pixel = 1 pixel) de um .pac."""
    ents = [e for e in tc.read_pac(pac) if e[0] != b'\0\0\0\0']
    cnv = tc.read_cnv(next(d for g, d in ents if g[:3] == b'cnv'))
    pngs = [i for i, (g, _) in enumerate(ents) if g[:3] == b'png']
    for c, im in pictures.items():
        t, x, y, _, _ = cnv[c]
        sheet = Image.open(io.BytesIO(ents[pngs[t]][1])).convert('RGBA')
        sheet.paste(im, (x, y))
        ents[pngs[t]] = (ents[pngs[t]][0], png(sheet))
    return tc.write_pac(ents)


def card(portrait):
    im = Image.new('RGBA', (112, 160))
    d = ImageDraw.Draw(im)
    for y in range(144):
        d.line((8, 8 + y, 103, 8 + y), fill=(20, 60 + y // 2, 150 + y // 2, 255))
    im.alpha_composite(fit(portrait, 92, 140, bottom=True), (10, 10))
    d.rectangle((8, 8, 103, 151), outline=(255, 200, 60, 255), width=2)
    return im


def next_id(game):
    n = 0
    for d in ('assets', 'files'):
        p = os.path.join(game, d)
        for f in os.listdir(p) if os.path.isdir(p) else []:
            m = re.fullmatch(r'chardemo(\d\d)\.pac', f.lower())
            n = max(n, int(m.group(1)) + 1) if m else n
    return n


def set_line(path, n, value, fill):
    lines = mr.text(path).splitlines() if os.path.exists(path) else []
    lines += [fill] * (n + 1 - len(lines))
    lines[n] = value
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('char')
    ap.add_argument('out')
    ap.add_argument('--id', type=int)
    ap.add_argument('--name')
    ap.add_argument('--poses')
    ap.add_argument('--game', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
    ap.add_argument('--install', action='store_true')
    a = ap.parse_args()
    base = os.path.dirname(os.path.abspath(a.char))
    sec = dict(reversed(mr.sections(mr.text(a.char))))
    info, files = mr.keys(sec.get('info', [])), mr.keys(sec.get('files', []))
    name = a.name or re.sub(r'(?i)[ _]*v(er)?[. ]*\d[\d._]*$', '', info.get('displayname') or info.get('name') or '').replace('_', ' ') or 'MUGEN'
    num = a.id if a.id is not None else next_id(a.game)
    if not 0 <= num <= 99:
        raise SystemExit('o numero do personagem vai de 0 a 99')
    sprite, anim = mr.inside(base, files.get('sprite')), mr.inside(base, files.get('anim'))
    if not sprite or not anim:
        raise SystemExit('faltam o .sff ou o .air citados no .def')
    sff, air = mr.open_sff(sprite, mr.read_act(mr.inside(base, files.get('pal1')))), mr.read_air(mr.text(anim))
    if 0 not in air:
        raise SystemExit('o .air nao tem a acao 0')
    cns = {p for p in (mr.inside(base, v) for k, v in files.items() if re.fullmatch(r'cns|st\d*|stcommon', k)) if p}
    sounds, snd = mr.state_sounds(sorted(cns)), mr.read_snd(mr.inside(base, files.get('sound')))
    cmd = mr.inside(base, files.get('cmd'))
    moves = mm.read_moves(mr.text(cmd), mm.read_states(sorted(cns)), air) if cmd else []
    extra = {int(x): int(y) for x, y in re.findall(r'(?m)^\s*(\d+)\s*=\s*(\d+)', mr.text(a.poses))} if a.poses else {}
    stand = to_image(next(s for s in (sff.get(f[0], f[1]) for f in air[0]) if s), 2)
    big = sff.get(9000, 1) or sff.get(9000, 0)
    portrait = to_image(big, 1) if big else stand
    nn = '%02d' % num
    load = lambda f: open(os.path.join(a.game, 'assets', f), 'rb').read()
    font = os.path.join(a.game, 'font.ttf')
    font = font if os.path.exists(font) else None
    demo = redraw(load('chardemo00.pac'), {0: label(368, 32, name, font, (255, 255, 255, 255)), 1: card(portrait),
                                           3: fit(stand, 368, 320, bottom=True), 4: fit(portrait, 160, 56, cover=True)})
    face = redraw(load('charf0000.pac'), {0: label(96, 24, name, font, (255, 230, 60, 255))})
    icon = png(fit(portrait, 96, 96, bottom=True, cover=True))
    for kind in ('highmem', 'lowmem'):
        out = os.path.join(a.out, kind)
        os.makedirs(os.path.join(out, 'Store'), exist_ok=True)
        data, n, tex, k, ns, ini, nm = build_char(load('char00.pac'), air, sff, sounds, snd, portrait, extra, kind == 'lowmem', moves, name)
        os.makedirs(os.path.join(out, 'Config', 'combos'), exist_ok=True)
        with open(os.path.join(out, 'Config', 'combos', 'char%s.ini' % nn), 'w', encoding='utf-8', newline='\n') as o:
            o.write(ini)
        for f, d in (('char%s.pac' % nn, data), ('chardemo%s.pac' % nn, demo), ('charf00%s.pac' % nn, face)):
            p = os.path.join(out, f)
            if kind == 'lowmem':
                import tcb_convert_assets as conv
                with tempfile.TemporaryDirectory() as tmp:
                    t = os.path.join(tmp, f)
                    with open(t, 'wb') as o:
                        o.write(d)
                    conv.convert_pac((t, p, conv.PROFILES['lowmem'], False, False))
            else:
                with open(p, 'wb') as o:
                    o.write(d)
        with open(os.path.join(out, 'Store', 'char%s.png' % nn), 'wb') as o:
            o.write(icon)
        print('%-8s char%s "%s": %d sprites (%dx) em %d texturas, %d sons, %d golpes, %.1f MB' % (
            kind, nn, name.encode('ascii', 'replace').decode(), n, k, tex, ns, nm, os.path.getsize(os.path.join(out, 'char%s.pac' % nn)) / 1e6))
    if a.install:
        dst = os.path.join(a.game, 'files')
        if not os.path.isdir(dst): dst = os.path.join(a.game, 'assets')   # instalacao nova: uma pasta so
        shutil.copytree(os.path.join(a.out, 'highmem'), dst, dirs_exist_ok=True)
        set_line(os.path.join(dst, 'Store', 'CharDescription.txt'), num, name + '|MUGEN', '')
        set_line(os.path.join(dst, 'Store', 'CharValues.txt'), num, '0', '0')
        sav = os.path.join(dst, 'Config', 'CharUnlocked.sav')
        old = mr.text(sav) if os.path.exists(sav) else ''
        if '%d:1' % num not in old.split():                                # libera o personagem
            with open(sav, 'a', encoding='utf-8', newline='\n') as f:
                f.write(('' if not old or old.endswith('\n') else '\n') + '%d:1\n' % num)
        print('instalado em', os.path.abspath(dst))


if __name__ == '__main__':
    main()
