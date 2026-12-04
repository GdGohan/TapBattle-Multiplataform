# HTML5 (Emscripten + SDL2)

**Status: experimental.** O job `html5` do CI compila `tcb.html`, mas o jogo não foi testado no navegador.

## Build

    emmake make -f Makefile.sdl EMSCRIPTEN=1 LDX="-sFORCE_FILESYSTEM=1" -j"$(nproc)"

Execute a partir de `projeto/PSP/android_psp_compat`, com o Emscripten (`emsdk`) ativo. O `Makefile.sdl` usa
`EMSCRIPTEN=1` para trocar o compilador por `emcc` e as flags do SDL2.

## Dados e arquivos

- Os dados do jogo vão empacotados no `.data` (`--preload-file`). O CI gera o `tcb.data` e o `tcb_data.js` a partir da pasta
  de assets e liga o `tcb_data.js` ao `tcb.html`. Sem assets, o HTML sai sem dados.
- `favicon-32.png`, `icon-192.png` (manifest) e `splash.png` (tela de carregamento do shell HTML).
- Pthreads precisam de COOP/COEP no servidor (`Cross-Origin-Opener-Policy: same-origin` e
  `Cross-Origin-Embedder-Policy: require-corp`).
<<<<<<< HEAD
=======

## Controles

Os mesmos do PC. Tabela completa no `README.md` da raiz.

Câmera e VR: câmera do navegador e VR lado a lado. Ver `../CAMERA_VR.md`.
>>>>>>> deec5fe (commit)
