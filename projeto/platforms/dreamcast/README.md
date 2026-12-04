# Sega Dreamcast (ELF, KallistiOS + SDL)
* Build: `source /opt/toolchains/dc/kos/environ.sh && make -C projeto/platforms/dreamcast`.
* **Memoria:** 16 MB de RAM + 8 MB de VRAM. Compila com `-DTCB_LOWMEM` (CLUT8 em todo sprite/fundo >= 32x32, mantido como indices +
  paleta no rasterizador: 1 byte/pixel em vez de 4). Isso resolve as texturas, **mas o heap do jogo (objetos Java traduzidos,
  `.pac` em RAM, ~27 MB so ate o titulo) ainda excede 16 MB**: precisa de carregamento por demanda dos `.pac` antes de rodar no
  aparelho real. O alvo existe para o CI conferir a compilacao e para essa evolucao.
* **SDL 1.2:** `src/sdl12_compat.h` (`-DTCB_SDL12`) traduz as chamadas SDL2 de `sdl_main.c` para o SDL 1.2 do kos-ports. Tela 640x480 RGB565
  com o quadro 480x272 centralizado (sem escala); controle do DC = joystick SDL (A=0 B=1 X=2 Y=3 L=4 R=5 START=7: ajuste se necessario).
* **Status:** nao validado em hardware/emulador.
<<<<<<< HEAD
=======

## Controles

A toca nos menus e ataca, B é o ki, o gatilho L toca no ícone do personagem. O cursor fica sempre visível nos menus e na disputa de poder. Tabela completa no `README.md` da raiz.
>>>>>>> deec5fe (commit)
