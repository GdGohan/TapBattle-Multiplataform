# PS Vita (VPK, vitasdk + SDL2)
* `sce_sys/icon0.png` 128x128, **PNG indexado (8 bits)** — exigencia do LiveArea.
* `sce_sys/livearea/contents/bg.png` 840x500 e `startup.png` 280x158, tambem indexados.
* `sce_sys/pic0.png` 960x544 (tela de inicio). O `template.xml` do LiveArea fica no CMakeLists do vitasdk.

## Vídeo

O SDL tem de usar o driver `VITA gxm` (nome exato em `sdl_main.c`). Com outro nome ele abre o vitaGL primeiro e o jogo cai ao criar o segundo contexto GXM.

## Controles

X toca nos menus e ataca, bola é o ki, L toca no ícone do personagem. Tabela completa no `README.md` da raiz.

Câmera e VR: câmeras do aparelho. Ver `../CAMERA_VR.md`.
