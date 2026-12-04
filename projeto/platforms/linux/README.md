# Linux (SDL2)

**Status:** o backend SDL2 foi testado no PC pelo autor. O job `sdl-linux` do CI compila o binário com matriz de OpenGL
ES 2 (`gles2`) e ES 1.1 (`gles1`).

## Build

Dependências (Debian/Ubuntu): `sudo apt-get install libsdl2-dev`.

    cd projeto/PSP/android_psp_compat
    make -f Makefile.sdl -j"$(nproc)"                       # gles2 (padrão)
    make -f Makefile.sdl EXTRA_CF=-DTCB_GLES1 -j"$(nproc)"  # gles1 (caminho GL 1.1 fixo)

O binário é `tcb_sdl`. Para mp4 (Story/Extra), compile antes o FFmpeg mínimo com `platforms/ffmpeg/build_ffmpeg.sh`
e passe `FF_PREFIX=<pasta>` ao `make`. Sem FFmpeg o jogo roda, mas os vídeos são pulados.

## Dados e ícone

Os dados do jogo (pasta `assets/` e `font.ttf`) são lidos de `TCB_ROOT`. Se a variável não estiver definida, o jogo usa a pasta
ao lado do executável. Exemplo: `TCB_ROOT=/caminho/com/assets ./tcb_sdl`.
O ícone para o menu de aplicativos é `tapbattle.png` (256x256). Para instalar:

    cp tapbattle.png ~/.local/share/applications/   # e crie o arquivo .desktop abaixo

```ini
[Desktop Entry]
Type=Application
Name=Tap Battle
Exec=tcb_sdl
Icon=tapbattle
Categories=Game;
```
<<<<<<< HEAD
=======

## Controles

Teclado, mouse e controle. `Z` toca nos menus, `Q` toca no ícone do personagem, `Alt+Enter` ou `F11` liga a tela cheia sem borda. Tabela completa no `README.md` da raiz.

Câmera e VR: webcam e VR lado a lado. Ver `../CAMERA_VR.md`.
>>>>>>> deec5fe (commit)
