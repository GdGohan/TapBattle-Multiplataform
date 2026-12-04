# Windows

Dois alvos: `tcb_pc.exe` (GDI, sem dependências) e `tcb_sdl.exe` (SDL2). **Status:** o backend SDL2 foi testado no PC pelo
autor; o build de Windows roda no CI (`sdl-windows`, cross-compilado com mingw-w64).

## Build (cross-compile no Linux, como o CI)

    cd projeto/PSP/android_psp_compat
    make -f Makefile.sdl MINGW=1 CC=i686-w64-mingw32-gcc SDL2=<pasta-do-SDL2>/i686-w64-mingw32 -j"$(nproc)"

`MINGW=1` liga o `tcb.rc` (ícone `tcb.ico`, 16 a 256 px) via `windres`. O SDL2 é a build `i686-w64-mingw32` do SDL 2.30.9.

## Build no Windows

`projeto/Tools/build_pc.ps1` compila o `tcb_pc.exe` (GDI). As ferramentas locais ficam em `toolchain/`, que não está no
repositório (ver `.gitignore`): instale w64devkit e Python com `javalang` nessa pasta, conforme as instruções do script.
<<<<<<< HEAD
=======

## Controles

Teclado, mouse e controle. `Z` toca nos menus, `Q` toca no ícone do personagem, `Alt+Enter` ou `F11` liga a tela cheia sem borda (o `tcb_pc.exe` só aceita `Alt+Enter`). Tabela completa no `README.md` da raiz.

Câmera e VR: webcam e VR, inclusive OpenXR (só no `tcb_sdl.exe`). Ver `../CAMERA_VR.md`.
>>>>>>> deec5fe (commit)
