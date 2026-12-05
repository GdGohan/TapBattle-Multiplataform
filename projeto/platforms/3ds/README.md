# Nintendo 3DS (3DSX, devkitARM + libctru + SDL2)
* `icon.png` 48x48 (SMDH). Os dados do jogo vao em `sdmc:/3ds/TapBattle/` (assets/ e font.ttf).
* Build: `cmake -S projeto/platforms/3ds -B build-3ds -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/3DS.cmake && cmake --build build-3ds`.
* Mesmo backend dos PCs (sdl_main.c + gles_soft.c, rasterizador em software). A tela de cima e 400x240: a imagem 480x272 e
  reduzida pelo SDL; rode no New 3DS (o rasterizador por software e pesado para o ARM11 do 3DS antigo).
* **Status: nao validado.** O job do CI e experimental (`continue-on-error`).

## Som

O console precisa do arquivo `sdmc:/3ds/dspfirm.cdc`, gerado pelo app DSP1. Sem ele o jogo fica mudo (o `log.txt` avisa).
No emulador (Citra, Azahar) o jogo cria um provisório ao abrir o áudio.

## Telas

Menus nas duas telas. Na luta, uma só: a de baixo com o controle por toque (opção do jogo), a de cima com o gamepad.

## Controles

A toca nos menus e ataca, B é o ki, L toca no ícone do personagem. Tabela completa no `README.md` da raiz.

Câmera e VR: câmeras do aparelho e tela 3D (versão GPU). Ver `../CAMERA_VR.md`.
