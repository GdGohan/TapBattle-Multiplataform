# Wii U (WUHB, devkitPPC + wut + SDL2)
* `icon.png` 128x128; `splash_tv.png` 1280x720 (TV); `splash_drc.png` 854x480 (GamePad). Usados por `wuhbtool`.
* Atencao: o Wii U e **big-endian**; o codigo traduzido le os .pac byte a byte (portavel), mas a camada ainda nao foi
  auditada para big-endian (ver UNSUPPORTED.md).

## Vídeo

Desenha pela GPU (SDL_Renderer). Pela CPU ficava entre 11 e 26 quadros por segundo; no Cemu, o título passou a 60. `--soft` volta para a CPU.

No Cemu, use Vulkan. Em OpenGL, numa Intel HD 520, a imagem sai errada com o mesmo arquivo que funciona em Vulkan.

Os avisos `RPLLoader: Section N uncompresses to...` do Cemu não são erro.

No Cemu, use **Vulkan**. No OpenGL (testado com Intel HD 520) só aparecem cores chapadas, sem as imagens; a causa ainda não foi encontrada.

## Controles

O botão A do SDL toca nos menus e ataca, B é o ki, L toca no ícone do personagem. Tabela completa no `README.md` da raiz.

Câmera e VR: câmera do GamePad. Ver `../CAMERA_VR.md`.
