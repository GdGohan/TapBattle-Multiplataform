# Wii (experimental)

**Nunca executado.** O código que não depende do SDL compila com o devkitPPC e só ficam faltando na ligação o `main` e as funções do SDL. O binário
completo é gerado pelo CI (job `wii`, pacote `wii-sdl2`).

## Instalar

No cartão SD: `apps/TapBattle/boot.dol`, `apps/TapBattle/meta.xml` e, na mesma pasta, `assets/` (use o pacote `TCB-assets-lowmem`), `files/` e `font.ttf`.

## O que falta confirmar (Dolphin ou console)

- Memória (88 MB; compilado com o modo de baixo consumo) e velocidade (CPU de 729 MHz, sem a GPU para o desenho do jogo).
- Controles: o jogo usa o `SDL_GameController`; o Wii Remote e o controle de GameCube podem precisar de um mapeamento.
- Rede, som e vídeo mp4 (sem FFmpeg, os vídeos são pulados).
- O Wii é big-endian, como o Wii U: a leitura dos `.pac` é portável, mas o resto não foi auditado.
