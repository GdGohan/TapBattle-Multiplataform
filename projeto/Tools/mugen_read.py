"""mugen_read.py - leitura dos arquivos de um personagem MUGEN 1.0/1.1 (.def, .sff v1/v2, .air, .snd, .act, PlaySnd dos .cns). Usado por mugen_convert.py."""
import io, os, re, struct, wave
from PIL import Image


def text(path):
    b = open(path, 'rb').read()
    for enc in ('utf-8-sig', 'shift_jis', 'latin-1'):
        try:
            return b.decode(enc)
        except UnicodeDecodeError:
            pass


def sections(txt):
    """[(nome em minusculas, [linhas sem comentario])]"""
    out = []
    for l in txt.splitlines():
        l = l.split(';')[0].strip()
        m = re.match(r'\[(.*?)\]', l)
        if m:
            out.append((m.group(1).strip().lower(), []))
        elif l and out:
            out[-1][1].append(l)
    return out


def keys(lines):
    d = {}
    for l in lines:
        if '=' in l:
            k, v = l.split('=', 1)
            d.setdefault(k.strip().lower(), v.strip().strip('"').strip())
    return d


def inside(base, rel):
    """Arquivo citado no .def, sem diferenciar maiusculas e sem sair da pasta do personagem."""
    if not rel:
        return None
    cur = base
    for part in rel.replace('\\', '/').split('/'):
        if part in ('', '.'):
            continue
        if part == '..' or not os.path.isdir(cur):
            return None
        hit = [f for f in os.listdir(cur) if f.lower() == part.lower()]
        if not hit:
            return None
        cur = os.path.join(cur, hit[0])
    return cur if os.path.isfile(cur) else None


class Sprite:
    """w, h, eixo x, y, indices (bytes) e paleta de 256 (r, g, b), com o indice 0 transparente; ou rgba pronto."""

    def __init__(self, w, h, ax, ay, idx=None, pal=None, rgba=None):
        self.w, self.h, self.ax, self.ay, self.idx, self.pal, self.rgba = w, h, ax, ay, idx, pal, rgba


def pcx(d):
    x0, y0, x1, y1 = struct.unpack_from('<4H', d, 4)
    w, h, bpl = x1 + 1 - x0, y1 + 1 - y0, struct.unpack_from('<H', d, 66)[0]
    out, p, n = bytearray(), 128, bpl * h
    while len(out) < n and p < len(d):
        b = d[p]
        p += 1
        if b >= 192 and p < len(d):
            out += bytes([d[p]]) * (b & 63)
            p += 1
        else:
            out.append(b)
    out += bytes(max(0, n - len(out)))
    return w, h, b''.join(bytes(out[y * bpl:y * bpl + w]) for y in range(h))


def rgb_pal(b):
    return [tuple(b[i:i + 3]) for i in range(0, 768, 3)]


class SffV1:
    def __init__(self, d, act):
        self.d, self.act, self.at, self.list = d, act, {}, []
        n, p = struct.unpack_from('<II', d, 20)
        while p and p + 32 <= len(d) and len(self.list) < n:
            nxt, ln, ax, ay, g, i, link, same = struct.unpack_from('<IIhhHHHB', d, p)
            self.at.setdefault((g, i), len(self.list))
            self.list.append((p + 32, ln, ax, ay, link, same))
            if nxt <= p:
                break
            p = nxt
        self.base = self.own_pal(0) if self.list else None

    def blob(self, k):
        p, ln = self.list[k][:2]
        return self.d[p:p + ln]

    def own_pal(self, k):
        b = self.blob(k)
        return b[-768:] if len(b) > 900 and b[-769] == 12 else None

    def palette(self, k, portrait=False):
        while k > 0 and self.list[k][5]:          # "mesma paleta do sprite anterior"
            k -= 1
        own = self.own_pal(k)
        if portrait and own:                      # os retratos (grupo 9000) tem paleta propria
            return rgb_pal(own)
        if self.act and (k == 0 or own is None or own == self.base):
            return self.act
        return rgb_pal(own) if own else [(i, i, i) for i in range(256)]

    def get(self, g, i):
        k = self.at.get((g, i))
        if k is None:
            return None
        src, seen = k, 0
        while self.list[src][1] == 0 and self.list[src][4] < len(self.list) and seen < 50:
            src, seen = self.list[src][4], seen + 1
        b = self.blob(src)
        if len(b) < 129 or b[0] != 10:
            return None
        w, h, idx = pcx(b)
        return Sprite(w, h, self.list[k][2], self.list[k][3], idx, self.palette(src, g == 9000))


def rle8(s, n):
    o, i = bytearray(), 0
    while len(o) < n and i < len(s):
        b = s[i]
        i += 1
        if b & 0xC0 == 0x40 and i < len(s):
            o += bytes([s[i]]) * (b & 63)
            i += 1
        else:
            o.append(b)
    return o


def rle5(s, n):
    o, i = bytearray(), 0
    while len(o) < n and i + 1 < len(s):
        run, dl, c = s[i], s[i + 1] & 127, 0
        colored = s[i + 1] & 128
        i += 2
        if colored:
            c = s[i]
            i += 1
        o += bytes([c]) * (run + 1)
        for b in s[i:i + dl]:
            o += bytes([b & 31]) * ((b >> 5) + 1)
        i += dl
    return o


def lz5(s, n):
    o, i, rec, nrec = bytearray(), 0, 0, 0
    while len(o) < n and i < len(s):
        ctl = s[i]
        i += 1
        for bit in range(8):
            if len(o) >= n or i >= len(s):
                break
            d = s[i]
            i += 1
            if ctl >> bit & 1:
                if d & 63 == 0:
                    dist, ln = (d << 2 | s[i]) + 1, s[i + 1] + 3
                    i += 2
                else:
                    rec |= (d & 0xC0) >> nrec
                    nrec += 2
                    ln = (d & 63) + 1
                    if nrec < 8:
                        dist = s[i] + 1
                        i += 1
                    else:
                        dist, rec, nrec = rec + 1, 0, 0
                if dist > len(o):
                    raise ValueError('LZ5 corrompido')
                for _ in range(ln):
                    o.append(o[-dist])
            elif d & 0xE0:
                o += bytes([d & 31]) * (d >> 5)
            else:
                o += bytes([d]) * (s[i] + 8)
                i += 1
    return o


class SffV2:
    def __init__(self, d):
        self.d, self.at, self.list = d, {}, []
        so, ns, po, np_, self.lo, _, self.to, _ = struct.unpack_from('<8I', d, 36)
        for k in range(ns):
            v = struct.unpack_from('<HHHHhhHBBIIHH', d, so + 28 * k)
            self.at.setdefault(v[:2], k)
            self.list.append(v)
        self.pals = [struct.unpack_from('<HHHHII', d, po + 16 * k) for k in range(np_)]

    def palette(self, k):
        v = self.pals[k]
        if v[5] == 0:
            v = self.pals[v[3]]
        b = self.d[self.lo + v[4]:self.lo + v[4] + v[5]]
        p = [tuple(b[i:i + 3]) for i in range(0, len(b) // 4 * 4, 4)]
        return (p + [(0, 0, 0)] * 256)[:256]

    def get(self, g, i):
        k = self.at.get((g, i))
        if k is None:
            return None
        me = v = self.list[k]
        for _ in range(50):
            if v[10]:
                break
            v = self.list[v[6]]
        w, h, fmt, depth = v[2], v[3], v[7], v[8]
        if not v[10] or not w or not h:
            return None
        p = (self.to if v[12] & 1 else self.lo) + v[9]
        raw = self.d[p:p + v[10]]
        if fmt == 0:
            if depth >= 24:
                im = Image.frombytes('RGB' if depth == 24 else 'RGBA', (w, h), raw[:w * h * depth // 8])
                return Sprite(w, h, me[4], me[5], rgba=im.convert('RGBA'))
            idx = raw
        elif fmt in (10, 11, 12):
            im = Image.open(io.BytesIO(raw[4:]))
            if im.mode not in ('P', 'L'):
                return Sprite(w, h, me[4], me[5], rgba=im.convert('RGBA'))
            idx = im.tobytes()
        else:
            idx = {2: rle8, 3: rle5, 4: lz5}[fmt](raw[4:], w * h)
        idx = bytes(idx[:w * h]) + bytes(max(0, w * h - len(idx)))
        return Sprite(w, h, me[4], me[5], idx, self.palette(me[11]))


def open_sff(path, act):
    d = open(path, 'rb').read()
    if d[:11] != b'ElecbyteSpr':
        raise SystemExit('%s nao e um .sff' % path)
    return SffV2(d) if d[15] == 2 else SffV1(d, act)


def read_act(path):
    b = open(path, 'rb').read() if path else b''
    return rgb_pal(b)[::-1] if len(b) >= 768 else None        # o .act guarda a paleta de tras para frente


def read_air(txt):
    """acao -> [(grupo, imagem, dx, dy, tempo, flip, area do Clsn1 (x0, y0, x1, y1) ou None)]"""
    out = {}
    for name, lines in sections(txt):
        m = re.match(r'begin action\s+(-?\d+)', name)
        if not m:
            continue
        fr, hit, base, cur = [], None, None, None
        for l in lines:
            c = re.match(r'clsn1(default)?\s*:\s*(\d+)', l.lower())
            if c:
                cur = 'base' if c.group(1) else 'hit'
                if c.group(1):
                    base = None
                else:
                    hit = None
                continue
            if l.lower().startswith('clsn2'):
                cur = None if ':' in l else cur
                continue
            c = re.match(r'clsn1\s*\[\d+\]\s*=\s*(-?\d+)\s*,\s*(-?\d+)\s*,\s*(-?\d+)\s*,\s*(-?\d+)', l.lower())
            if c:
                x0, y0, x1, y1 = map(int, c.groups())
                old = base if cur == 'base' else hit
                box = (min(x0, x1), min(y0, y1), max(x0, x1), max(y0, y1))
                if old:
                    box = (min(old[0], box[0]), min(old[1], box[1]), max(old[2], box[2]), max(old[3], box[3]))
                if cur == 'base':
                    base = box
                else:
                    hit = box
                continue
            p = [x.strip() for x in l.split(',')]
            try:
                v = [int(x) for x in p[:5]]
            except ValueError:
                continue
            if len(v) == 5:
                fr.append((v[0], v[1], v[2], v[3], v[4], p[5].upper() if len(p) > 5 else '', hit or base))
                hit = None
        if fr:
            out.setdefault(int(m.group(1)), fr)
    return out


def read_snd(path):
    out = {}
    d = open(path, 'rb').read() if path else b''
    if d[:11] != b'ElecbyteSnd':
        return out
    n, p = struct.unpack_from('<II', d, 16)
    for _ in range(n):
        if not p or p + 16 > len(d):
            break
        nxt, ln, g, i = struct.unpack_from('<IIII', d, p)
        out.setdefault((g, i), d[p + 16:p + 16 + ln])
        if nxt <= p:
            break
        p = nxt
    return out


def state_sounds(files):
    """estado ou acao -> sons proprios (grupo, indice) tocados nele"""
    out = {}
    for f in files:
        names = []
        for name, lines in sections(text(f)):
            k = keys(lines)
            m = re.match(r'statedef\s+(-?\d+)', name)
            if m:
                names = {int(m.group(1))}
                if re.fullmatch(r'\d+', k.get('anim', '')):
                    names.add(int(k['anim']))
            elif k.get('type', '').lower() == 'playsnd':
                v = re.match(r'[sS]?\s*(\d+)\s*,\s*(\d+)', k.get('value', ''))
                for s in names if v else ():
                    out.setdefault(s, []).append((int(v.group(1)), int(v.group(2))))
    return out


def to_wav(data, rate=22050, limit=4.0):
    """WAV PCM de 16 bits, mono, 22050 Hz, como os sons do jogo."""
    try:
        w = wave.open(io.BytesIO(data))
        ch, sw, r, n = w.getnchannels(), w.getsampwidth(), w.getframerate(), w.getnframes()
        raw = w.readframes(min(n, int(r * limit)))
    except (wave.Error, EOFError, struct.error):
        return None
    if sw == 1:
        s = [(b - 128) << 8 for b in raw]
    elif sw == 2:
        s = list(struct.unpack('<%dh' % (len(raw) // 2), raw[:len(raw) // 2 * 2]))
    else:
        return None
    if ch > 1:
        s = [sum(s[i:i + ch]) // ch for i in range(0, len(s) - ch + 1, ch)]
    if not s:
        return None
    last, v = len(s) - 1, []
    for i in range(max(1, len(s) * rate // r)):
        a, f = divmod(i * r, rate)
        a = min(a, last)
        v.append(s[a] + (s[min(a + 1, last)] - s[a]) * f // rate)
    o = io.BytesIO()
    with wave.open(o, 'wb') as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(rate)
        out.writeframes(struct.pack('<%dh' % len(v), *v))
    return o.getvalue()


def silence():
    b = io.BytesIO()
    with wave.open(b, 'wb') as w:
        w.setparams((1, 2, 22050, 0, 'NONE', ''))
        w.writeframes(bytes(2200))
    return b.getvalue()
