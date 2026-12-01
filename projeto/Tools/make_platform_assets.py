#!/usr/bin/env python3
"""Gera as pastas de recursos por plataforma (icone, splash/fundo).

    make_platform_assets.py [--icon ASSETS/main_icon.png] [--src ASSETS/PSP_PACKAGE] [--out platforms]

Fontes: o icone de todas as plataformas e ASSETS/main_icon.png (quadrado); os fundos/splash usam PIC1.PNG do pacote
PSP (480x272). O PSP continua com o ICON0.PNG proprio (faixa 144x80 do XMB, formato diferente).
Cada pasta tem um README.md com as exigencias do formato.
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)


def fit(img, w, h, bg=(0, 0, 0, 0)):
    """Redimensiona mantendo a proporcao e centraliza num quadro w x h."""
    im = img.convert('RGBA')
    s = min(w / im.width, h / im.height)
    im = im.resize((max(1, int(im.width * s)), max(1, int(im.height * s))), Image.LANCZOS)
    out = Image.new('RGBA', (w, h), bg)
    out.paste(im, ((w - im.width) // 2, (h - im.height) // 2), im)
    return out


def banner(icon, bg, w, h):
    """Retangulo w x h: fundo (PIC1) com o icone centralizado na altura toda."""
    base = cover(bg, w, h)
    ic = fit(icon, h, h)
    base.alpha_composite(ic, ((w - ic.width) // 2, (h - ic.height) // 2))
    return base


def cover(img, w, h):
    """Preenche w x h (corta o excesso), para fundos/splash."""
    im = img.convert('RGBA')
    s = max(w / im.width, h / im.height)
    im = im.resize((int(im.width * s + 0.5), int(im.height * s + 0.5)), Image.LANCZOS)
    x, y = (im.width - w) // 2, (im.height - h) // 2
    return im.crop((x, y, x + w, y + h))


def square_icon(icon, bg, n):
    """Icone quadrado n x n: main_icon.png redimensionado (sobre o fundo, caso tenha transparencia)."""
    base = cover(bg, n, n)
    ic = cover(icon, n, n)
    base.alpha_composite(ic)
    return base


# plataforma -> lista de (arquivo, gerador(icon, bg) -> Image, modo de salvamento) + texto do README
SPECS = {
    'psp': ([], """# PSP (EBOOT.PBP)
Usa os arquivos de `projeto/ASSETS/PSP_PACKAGE` (o Makefile do PSP os embute no EBOOT):
* `ICON0.PNG` 144x80 (icone do XMB), `ICON1.PMF` (icone animado, opcional), `PIC0.PNG` 310x180 (informacao),
  `PIC1.PNG` 480x272 (fundo), `SND0.AT3` (som do XMB). Ver `projeto/DOCUMENTATION/PSP_PACKAGE_ASSETS.md`.
"""),
    'vita': ([
        ('sce_sys/icon0.png', lambda i, b: square_icon(i, b, 128), 'P'),
        ('sce_sys/livearea/contents/bg.png', lambda i, b: cover(b, 840, 500), 'P'),
        ('sce_sys/livearea/contents/startup.png', lambda i, b: banner(i, b, 280, 158), 'P'),
        ('sce_sys/pic0.png', lambda i, b: cover(b, 960, 544), 'P'),
    ], """# PS Vita (VPK, vitasdk + SDL2)
* `sce_sys/icon0.png` 128x128, **PNG indexado (8 bits)** — exigencia do LiveArea.
* `sce_sys/livearea/contents/bg.png` 840x500 e `startup.png` 280x158, tambem indexados.
* `sce_sys/pic0.png` 960x544 (tela de inicio). O `template.xml` do LiveArea fica no CMakeLists do vitasdk.
"""),
    'switch': ([
        ('icon.jpg', lambda i, b: square_icon(i, b, 256), 'JPEG'),
    ], """# Nintendo Switch (NRO, devkitA64 + libnx + SDL2)
* `icon.jpg` 256x256 **JPEG** (usado por `nacptool`/`elf2nro --icon`).
"""),
    'wiiu': ([
        ('icon.png', lambda i, b: square_icon(i, b, 128), 'PNG'),
        ('splash_tv.png', lambda i, b: cover(b, 1280, 720), 'PNG'),
        ('splash_drc.png', lambda i, b: cover(b, 854, 480), 'PNG'),
    ], """# Wii U (WUHB, devkitPPC + wut + SDL2)
* `icon.png` 128x128; `splash_tv.png` 1280x720 (TV); `splash_drc.png` 854x480 (GamePad). Usados por `wuhbtool`.
* Atencao: o Wii U e **big-endian**; o codigo traduzido le os .pac byte a byte (portavel), mas a camada ainda nao foi
  auditada para big-endian (ver UNSUPPORTED.md).
"""),
    'android': ([
        (f'res/mipmap-{d}/ic_launcher.png', (lambda n: (lambda i, b: square_icon(i, b, n)))(n), 'PNG')
        for d, n in (('mdpi', 48), ('hdpi', 72), ('xhdpi', 96), ('xxhdpi', 144), ('xxxhdpi', 192))
    ], """# Android (APK, NDK + SDL2: x86, x86_64, armeabi-v7a, arm64-v8a)
* `res/mipmap-*/ic_launcher.png` 48/72/96/144/192 px. Projeto Gradle: o `android-project` do SDL2 com este `res/`.
"""),
    'ios': ([
        ('AppIcon.appiconset/icon-1024.png', lambda i, b: square_icon(i, b, 1024).convert('RGB'), 'PNG'),
        ('AppIcon.appiconset/icon-180.png', lambda i, b: square_icon(i, b, 180).convert('RGB'), 'PNG'),
        ('AppIcon.appiconset/icon-120.png', lambda i, b: square_icon(i, b, 120).convert('RGB'), 'PNG'),
        ('LaunchImage.png', lambda i, b: cover(b, 1334, 750), 'PNG'),
    ], """# iOS (Xcode + SDL2)
* Icones **sem transparencia** (a App Store recusa canal alfa): 1024, 180, 120. `LaunchImage.png` paisagem.
"""),
    'windows': ([
        ('tcb.ico', lambda i, b: square_icon(i, b, 256), 'ICO'),
    ], """# Windows (tcb_pc.exe GDI ou tcb_sdl.exe SDL2)
* `tcb.ico` com 16..256 px; `tcb.rc` embute o icone no `tcb_sdl.exe` (Makefile.sdl MINGW=1, via windres).
"""),
    'linux': ([
        ('tapbattle.png', lambda i, b: square_icon(i, b, 256), 'PNG'),
    ], """# Linux (SDL2)
* `tapbattle.png` 256x256 + `tapbattle.desktop` (ver abaixo) em `~/.local/share/applications`.
"""),
    'macos': ([
        ('icon_512.png', lambda i, b: square_icon(i, b, 512), 'PNG'),
    ], """# macOS (SDL2)
* `icon_512.png` 512x512 -> `iconutil` gera o `.icns` do bundle `.app`.
"""),
    'html5': ([
        ('favicon-32.png', lambda i, b: square_icon(i, b, 32), 'PNG'),
        ('icon-192.png', lambda i, b: square_icon(i, b, 192), 'PNG'),
        ('splash.png', lambda i, b: cover(b, 960, 544), 'PNG'),
    ], """# HTML5 (Emscripten + SDL2)
* `favicon-32.png`, `icon-192.png` (manifest), `splash.png` (tela de carregamento do shell HTML).
* Os dados do jogo vao no `.data` (`--preload-file`); o navegador precisa de COOP/COEP para pthreads.
"""),
}


def main():
    a = sys.argv[1:]
    src = a[a.index('--src') + 1] if '--src' in a else os.path.join(ROOT, 'ASSETS', 'PSP_PACKAGE')
    out = a[a.index('--out') + 1] if '--out' in a else os.path.join(ROOT, 'platforms')
    icon_path = a[a.index('--icon') + 1] if '--icon' in a else os.path.join(ROOT, 'ASSETS', 'main_icon.png')
    icon = Image.open(icon_path)
    bg = Image.open(os.path.join(src, 'PIC1.PNG'))
    n = 0
    for plat, (files, readme) in SPECS.items():
        d = os.path.join(out, plat)
        os.makedirs(d, exist_ok=True)
        for rel, gen, mode in files:
            p = os.path.join(d, rel)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            im = gen(icon, bg)
            if mode == 'P':                       # Vita: PNG indexado de 8 bits
                im.convert('RGB').quantize(256).save(p, 'PNG')
            elif mode == 'JPEG':
                im.convert('RGB').save(p, 'JPEG', quality=92)
            elif mode == 'ICO':
                im.save(p, 'ICO', sizes=[(16, 16), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)])
            else:
                im.save(p, 'PNG')
            n += 1
        with open(os.path.join(d, 'README.md'), 'w', encoding='utf-8', newline='\n') as f:
            f.write(readme)
            if plat == 'linux':
                f.write('\n```ini\n[Desktop Entry]\nType=Application\nName=Tap Battle\nExec=tcb_sdl\nIcon=tapbattle\nCategories=Game;\n```\n')
    print(f'{n} imagens geradas em {out}')


if __name__ == '__main__':
    main()
