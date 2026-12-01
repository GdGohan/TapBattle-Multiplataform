# Nintendo 3DS (3DSX, devkitARM + libctru + SDL2)
* `icon.png` 48x48 (SMDH). Os dados do jogo vao em `sdmc:/3ds/TapBattle/` (assets/ e font.ttf).
* Build: `cmake -S projeto/platforms/3ds -B build-3ds -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/3DS.cmake && cmake --build build-3ds`.
* Mesmo backend dos PCs (sdl_main.c + gles_soft.c, rasterizador em software). A tela de cima e 400x240: a imagem 480x272 e
  reduzida pelo SDL; rode no New 3DS (o rasterizador por software e pesado para o ARM11 do 3DS antigo).
* **Status: nao validado.** O job do CI e experimental (`continue-on-error`).
