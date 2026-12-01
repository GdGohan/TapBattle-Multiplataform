# PlayStation 2 (ELF, ps2sdk + SDL2)
* Roda de `mass:/TapBattle/` (pendrive) ou `host:`. Build: ver `CMakeLists.txt`.
* **Memoria:** 32 MB de RAM (4 MB de VRAM). O CMake ja usa `-DTCB_LOWMEM` (texturas CLUT8 mantidas como indices + paleta no
  rasterizador). O heap do jogo (~27 MB so ate o titulo) ainda precisa de carregamento por demanda dos `.pac`.
* **Status:** nao validado (job experimental, `continue-on-error`).
