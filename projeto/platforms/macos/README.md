# macOS (SDL2)

**Status:** experimental. O job `sdl-macos` do CI compila o binário `arm64` com `clang`.

## Build

    brew install sdl2
    cd projeto/PSP/android_psp_compat
    make -f Makefile.sdl CC=clang -j"$(sysctl -n hw.ncpu)"

Para mp4 (Story/Extra), compile o FFmpeg mínimo com `sh projeto/platforms/ffmpeg/build_ffmpeg.sh /tmp/ff` e passe
`FF_PREFIX=/tmp/ff` ao `make`.

## Ícone do app

`icon_512.png` (512x512) vira o `.icns` do bundle `.app`:

    mkdir -p AppIcon.iconset
    # gere icon_16x16 até icon_512x512, com as versões @2x, a partir de icon_512.png, dentro de AppIcon.iconset/
    iconutil -c icns AppIcon.iconset -o AppIcon.icns
<<<<<<< HEAD
=======

## Controles

Teclado, mouse e controle. `Z` toca nos menus, `Q` toca no ícone do personagem, `Alt+Enter` ou `F11` liga a tela cheia sem borda. Tabela completa no `README.md` da raiz.

Câmera e VR: webcam e VR lado a lado. Ver `../CAMERA_VR.md`.
>>>>>>> deec5fe (commit)
