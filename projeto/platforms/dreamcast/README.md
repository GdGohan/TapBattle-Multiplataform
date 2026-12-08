# Sega Dreamcast (ELF, KallistiOS + SDL)
* Build: `source /opt/toolchains/dc/kos/environ.sh && make -C projeto/platforms/dreamcast`.
* **Memoria:** 16 MB de RAM + 8 MB de VRAM. Compila com `-DTCB_LOWMEM` (CLUT8 em todo sprite/fundo >= 32x32, mantido como indices +
  paleta no rasterizador: 1 byte/pixel em vez de 4). Isso resolve as texturas, **mas o heap do jogo (objetos Java traduzidos,
  `.pac` em RAM, ~27 MB so ate o titulo) ainda excede 16 MB**: precisa de carregamento por demanda dos `.pac` antes de rodar no
  aparelho real. O alvo existe para o CI conferir a compilacao e para essa evolucao.
* **SDL 1.2:** `src/sdl12_compat.h` (`-DTCB_SDL12`) traduz as chamadas SDL2 de `sdl_main.c` para o SDL 1.2 do kos-ports. Tela 640x480 RGB565
  com o quadro 480x272 centralizado (sem escala); controle do DC = joystick SDL (A=0 B=1 X=2 Y=3 L=4 R=5 START=7: ajuste se necessario).
* **Imagem de CD:** o perfil lowmem compila `Dump/` da base e dos mods em `.pac` pelo PacTool (inclui `Mods/<id>/Dump/` e `Mods/<id>/assets/Dump/`). Com `assets_zip_url`, o job `dreamcast-cdi` gera `TapBattle-DC.cdi` (artefatos `TCB-Dreamcast-CDI-*`) com o `mkdcdisc`:
  o jogo e os dados lowmem no mesmo disco, lidos de `/cd`. Também gera um CDI pré-mesclado para cada `assets/Mods/<id>/assets`: os arquivos do mod
  substituem os correspondentes da base; `TapBattle-DC-<id>-<hash>.cdi` fica no artefato `TCB-Dreamcast-CDI-Mods-*`. Cada imagem já usa aquele conteúdo sem
  precisar do seletor de mods. O ELF à parte continua no artefato `TCB-Dreamcast-*`. O disco nao grava save.
  **A imagem deve falhar por falta de memoria** enquanto o item "Memoria" acima nao for resolvido.
* **Status:** nao validado em hardware/emulador.

## Controles

A toca nos menus e ataca, B é o ki, o gatilho L toca no ícone do personagem. O cursor fica sempre visível nos menus e na disputa de poder. Tabela completa no `README.md` da raiz.
