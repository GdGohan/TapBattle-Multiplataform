#!/usr/bin/env python3
"""make_ui_defaults.py - gera src/ui_defaults_data.h: imagens da sala de musica e da loja que o jogo cria em files/ quando faltam.

Rode depois de trocar uma imagem de base/assets/Config/MusicRoom ou base/assets/Store (ui_*, window9_*, icBg, icFg).
"""
import glob, io, os
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
OUT = os.path.join(ROOT, 'projeto', 'PSP', 'android_psp_compat', 'src', 'ui_defaults_data.h')


def main():
    blobs, rows = [], []
    for pat in ('Config/MusicRoom/*.jpg', 'Config/ModLoader/*', 'Store/ui_*.png', 'Store/window9_*.png', 'Store/ic[BF]g.png'):
        for f in sorted(glob.glob(os.path.join(ROOT, 'base', 'assets', pat))):
            data = open(f, 'rb').read()
            if f.endswith('.jpg'):
                im = Image.open(io.BytesIO(data)).convert('RGB')
                im.thumbnail((480, 480), Image.LANCZOS)
                b = io.BytesIO()
                im.save(b, 'JPEG', quality=80, optimize=True)
                data = b.getvalue()
            if data not in blobs:
                blobs.append(data)
            rows.append((os.path.relpath(f, os.path.join(ROOT, 'base', 'assets')).replace(os.sep, '/'), blobs.index(data)))
    with open(OUT, 'w', encoding='ascii', newline='\n') as o:
        o.write('/* gerado por Tools/make_ui_defaults.py */\n')
        for i, d in enumerate(blobs):
            o.write('static const unsigned char D%d[] = {\n' % i)
            for k in range(0, len(d), 32):
                o.write(','.join(map(str, d[k:k + 32])) + ',\n')
            o.write('};\n')
        o.write('static const struct { const char *path; const unsigned char *data; unsigned size; } FILES[] = {\n')
        for p, i in rows:
            o.write('  { "%s", D%d, sizeof D%d },\n' % (p, i, i))
        o.write('};\n')
    print('%d arquivos, %d imagens, %d bytes' % (len(rows), len(blobs), sum(map(len, blobs))))


if __name__ == '__main__':
    main()
