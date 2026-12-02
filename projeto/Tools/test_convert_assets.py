#!/usr/bin/env python3
"""Teste do conversor de texturas (Tools/tcb_convert_assets.py): PNG sintetico -> .pac -> PTXC -> volta, sem depender de assets reais."""
import io, os, struct, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tcb_convert_assets as T
from PIL import Image


def png(im):
    b = io.BytesIO(); im.save(b, 'PNG'); return b.getvalue()


def main():
    # sprite 200x180 com transparencia ao redor e um degrade (mais de 255 cores -> median-cut)
    sp = Image.new('RGBA', (200, 180), (0, 0, 0, 0))
    for y in range(40, 140):
        for x in range(50, 150):
            sp.putpixel((x, y), ((x * 3) & 255, (y * 5) & 255, (x + y) & 255, 255 if (x + y) % 7 else 128))
    opaque = Image.new('RGBA', (256, 256), (10, 200, 30, 255))
    small = Image.new('RGBA', (16, 16), (255, 0, 0, 0)); small.putpixel((3, 3), (255, 0, 0, 255))
    ents = [(b'png\0\0\0\0\0', png(sp)), (b'png\0\0\0\0\0', png(opaque)), (b'png\0\0\0\0\0', png(small)), (b'bin\0\0\0\0\0', b'\x01\x02\x03')]
    with tempfile.TemporaryDirectory() as d:
        a, b = os.path.join(d, 'in'), os.path.join(d, 'out'); os.makedirs(a)
        open(os.path.join(a, 't.pac'), 'wb').write(T.build_pac(ents))
        open(os.path.join(a, 'x.ogg'), 'wb').write(b'OggS')
        sys.argv = ['x', a, b, '--profile', 'psp', '--jobs', '1', '--verify']
        assert T.main() == 0
        out = T.pac_entries(open(os.path.join(b, 't.pac'), 'rb').read())
        assert [t[:3] for t, _ in out] == [b'png', b'png', b'png', b'bin'], out
        assert out[0][1][:4] == b'PTXC', 'sprite deveria virar PTXC'
        assert out[1][1][:4] == b'\x89PNG', 'opaco fica PNG sem --opaque'
        assert out[2][1][:4] == b'\x89PNG', 'pequeno fica PNG'
        assert out[3][1] == b'\x01\x02\x03'
        assert open(os.path.join(b, 'x.ogg'), 'rb').read() == b'OggS'
        im = T.decode_ptxc(out[0][1]); assert im.size == (200, 180)
        h = out[0][1]; w, hh, x0, y0, cw, ch, pw, ph = struct.unpack_from('<HHHHHHHH', h, 6)
        assert (x0, y0) == (49, 39) and (cw, ch) == (102, 102) and (pw, ph) == (128, 128), (x0, y0, cw, ch, pw, ph)
        assert im.getpixel((0, 0))[3] == 0 and im.getpixel((100, 90))[3] > 0
        # idempotente: converter a saida de novo nao muda nada
        c = os.path.join(d, 'out2'); sys.argv = ['x', b, c, '--profile', 'psp', '--jobs', '1']; T.main()
        assert open(os.path.join(c, 't.pac'), 'rb').read() == open(os.path.join(b, 't.pac'), 'rb').read()
        # --opaque converte o fundo (256x256 >= 128x128) e perfil pc copia tudo igual
        c = os.path.join(d, 'out3'); sys.argv = ['x', a, c, '--profile', 'psp', '--jobs', '1', '--opaque']; T.main()
        assert T.pac_entries(open(os.path.join(c, 't.pac'), 'rb').read())[1][1][:4] == b'PTXC'
        c = os.path.join(d, 'out4'); sys.argv = ['x', a, c, '--profile', 'pc', '--jobs', '1']; T.main()
        assert open(os.path.join(c, 't.pac'), 'rb').read() == open(os.path.join(a, 't.pac'), 'rb').read()
    print('OK')


if __name__ == '__main__':
    main()
