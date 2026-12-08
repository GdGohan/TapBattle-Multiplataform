"""Prepara os dados do jogo para o celular: texturas com paleta de 256 cores (em /t/numero), vozes e sons de 8 kHz. O resto do .pac fica igual."""
import array, glob, hashlib, io, os, struct, subprocess, sys, tempfile
from PIL import Image
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'javame'))
import recursos
KEEP = (b'png', b'act', b'bin', b'cnv', b'dac', b'spr', b'wav')


class Data:
    def __init__(self, assets, out, scale):
        self.a, self.out, self.k, self.seen = assets, out, scale, {}
        os.makedirs(os.path.join(out, 't'), exist_ok=True)
        os.makedirs(os.path.join(out, 'se'), exist_ok=True)

    def texture(self, png):                                     # devolve o numero que fica no lugar do PNG
        h = hashlib.md5(png).digest()
        if h not in self.seen:
            n = self.seen[h] = len(self.seen)
            im = Image.open(io.BytesIO(png)).convert('RGBA')
            W, H = im.size
            if self.k > 1 and W > 64:                           # media com a cor pesada pela transparencia, para nao escurecer a borda
                im = im.convert('RGBa').resize((W // self.k, H // self.k), Image.BOX).convert('RGBA')
            q = im.quantize(256, method=Image.FASTOCTREE, dither=Image.NONE)
            pal = bytes(q.palette.getdata()[1]) if q.palette.mode == 'RGBA' else b''
            pal = (pal + bytes(1024))[:1024]
            with open(os.path.join(self.out, 't', str(n)), 'wb') as o:
                o.write(struct.pack('>4H', W, H, *im.size) + pal + q.tobytes())
        return struct.pack('>H', self.seen[h])

    @staticmethod
    def wav(d):                                                 # 8 kHz, mono, 8 bits
        p, ch, rate, bits = 12, 1, 22050, 16
        while p + 8 <= len(d):
            t, n = struct.unpack_from('<4sI', d, p)
            if t == b'fmt ':
                ch, rate = struct.unpack_from('<HI', d, p + 10)
                bits = struct.unpack_from('<H', d, p + 22)[0]
            if t == b'data':
                break
            p += 8 + n + (n & 1)
        s = array.array('h' if bits == 16 else 'B', d[p + 8:p + 8 + n // (ch * bits // 8) * (ch * bits // 8)])[::ch]
        if bits == 16:
            s = [128 + (v >> 8) for v in s]
        k = max(1, round(rate / 8000))                              # media dos pontos que viram um
        o = bytes(sum(s[a:a + k]) // k for a in (i * rate // 8000 for i in range((len(s) - k) * 8000 // rate)))
        return struct.pack('<4sI4s4sIHHIIHH4sI', b'RIFF', 36 + len(o), b'WAVE', b'fmt ', 16, 1, 1, 8000, 8000, 1, 8, b'data', len(o)) + o

    def pack(self, d, o):
        n, e, body = struct.unpack_from('<H', d, o)[0], [], b''
        base = o + 2 + 16 * n
        for i in range(n):
            p, s, t = struct.unpack_from('<II8s', d, o + 2 + 16 * i)
            kind, b = t[:4].strip(b'\0'), d[base + p:base + p + s]
            if kind not in KEEP:
                continue
            if kind == b'png':
                b = self.texture(b)
            elif kind == b'spr' and s:
                b = self.pack(d, base + p)
            elif kind == b'wav':
                b = self.wav(b)
            e.append(struct.pack('<II8s', len(body), len(b), t))
            body += b
        return struct.pack('<H', len(e)) + b''.join(e) + body

    def run(self, names):
        for n in names:
            with open(os.path.join(self.a, n), 'rb') as f:
                d = f.read()
            d = self.pack(d, 0) if n.endswith('.pac') else self.texture(d) if n.endswith('.png') else d
            with open(os.path.join(self.out, n), 'wb') as f:
                f.write(d)

        with open(os.path.join(self.out, 'sjis'), 'wb') as f:        # tabela Shift_JIS -> Unicode
            for a in (*range(0x81, 0xA0), *range(0xE0, 0xF0)):
                for b in range(0x40, 0x100):
                    u = bytes([a, b]).decode('cp932', 'replace')
                    f.write(struct.pack('>H', ord(u) if len(u) == 1 and ord(u) != 0xFFFD else 32))

    def icon(self, fallback=None):                              # usa assets base se o mod nao substituir o cenario/logo
        source = self.a
        required = ('back00.pac', 'select0.pac')
        if not all(os.path.isfile(os.path.join(source, n)) for n in required):
            if fallback and all(os.path.isfile(os.path.join(fallback, n)) for n in required):
                source = fallback
            else:
                raise FileNotFoundError('icon.png requer back00.pac e select0.pac nos assets do mod ou nos assets base')
        bg = recursos.stage(os.path.join(source, 'back00.pac'), .5).resize((48, 48)).convert('RGBA')
        t = recursos.Pac(os.path.join(source, 'select0.pac')).tex[1]
        t = t.crop(t.getbbox())
        bg.alpha_composite(recursos.shrink(t, 48 / t.width), (0, 2))
        bg.convert('RGB').quantize(64).save(os.path.join(self.out, 'icon.png'), optimize=True)

    def sounds(self, gcc):
        tp = os.path.join(recursos.HERE, '..', '..', 'PSP', 'android_psp_compat', 'third_party')
        env = dict(os.environ, PATH=os.path.dirname(gcc) + os.pathsep + os.environ.get('PATH', ''))
        with tempfile.TemporaryDirectory() as t:
            c, exe = os.path.join(t, 's.c'), os.path.join(t, 's.exe')
            with open(c, 'w') as f:
                f.write(recursos.C_SOM)
            subprocess.run([gcc, '-O1', '-w', '-I', tp, c, '-o', exe, '-lm'], check=True, env=env)
            for f in glob.glob(os.path.join(self.a, 'se_*.ogg')):
                subprocess.run([exe, f, os.path.join(self.out, 'se', str(int(os.path.basename(f)[3:-4]))), '24000'], check=True)
        recursos.music(self.a, gcc, {n: os.path.join(self.out, 'bgm_%02d.mid' % n) for n in range(17)})
