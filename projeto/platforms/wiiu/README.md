# Wii U (WUHB, devkitPPC + wut + SDL2)
* `icon.png` 128x128; `splash_tv.png` 1280x720 (TV); `splash_drc.png` 854x480 (GamePad). Usados por `wuhbtool`.
* Atencao: o Wii U e **big-endian**; o codigo traduzido le os .pac byte a byte (portavel), mas a camada ainda nao foi
  auditada para big-endian (ver UNSUPPORTED.md).
