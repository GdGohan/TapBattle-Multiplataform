# AndroidToPSP — Tap Battle / GdGohan (port Java → C → PSP)

## Estrutura
- `java/` — fontes Java do jogo (entrada do tradutor).
- `assets/` — dados do jogo (.pac, .ogg, Config, Store...). Copiar para `ms0:/PSP/GAME/TCB/assets/`.
- `paquete_psp/` — pacote XMB (ícones, `font.ttf` M PLUS 1p com licença).
- `projeto/PORT_C/` — C gerado por `Tools/j2c.py` + correções manuais (`include/jdk_shim.h` = shim do JDK).
- `projeto/PSP/android_psp_compat/` — camada Android→PSP (GU, áudio, rede, UI) + `test/`.
- `projeto/Tools/` — tradutor `j2c.py`, auditorias, scripts de build.
- `projeto/DOCUMENTATION/` — documentação; **`HISTORICO.md`** = todas as rodadas.
- `projeto/ASSETS/` — APK desempacotado (referência) e pacote PSP.

## Build PSP
Requer pspdev (psp-gcc 15.x, `psp-fixup-imports`):

    cd projeto/PSP/android_psp_compat && make NO_FIXUP_IMPORTS=0

Copie `EBOOT.PBP` para `ms0:/PSP/GAME/TCB/` (PPSSPP: `~/.config/ppsspp/PSP/GAME/TCB/`). O `EBOOT.PBP` não vem no pacote: é gerado pelo build. Log em `ms0:/PSP/GAME/TCB/log.txt`. Precisa de PSP-2000+ (ou PPSSPP): o pico de heap até o título é ~37 MB.

## Depuração no PC (não é um port jogável)
O mesmo C roda em 32 bits com um rasterizador por software que salva `.ppm` (sem janela/áudio/entrada):

    cd projeto/PSP/android_psp_compat
    make -f Makefile.game_host            # precisa de gcc-multilib; use SAN= para sem ASan
    HOST_ROOT=/pasta/com/assets HOST_FRAMES=900 HOST_SHOT_EVERY=100 ./tcb_host

Variáveis: `HOST_SHOT_DIR`, `HOST_DUMP_TEX=1` (salva texturas sobre magenta), `HOST_TRACE_GL=<quadro>`, `HOST_TRACE_STATE=1`, `HOST_LOCALE`.
Testes: `projeto/Tools/test_j2c_regressions.py` (tradutor, precisa de `javalang`) e `test/test_io.c` (I/O do shim).

## Estado (rodada 9)
- Rodada 9 reaplica as correções de áudio/desempenho/memória da rodada 8 (ver `projeto/DOCUMENTATION/CHANGES_rodada9.md`). Não validado em PSP/PPSSPP.
- Sem coletor de lixo (apenas rastreamento).

## Estado anterior (rodada 7)
- Chega à tela de título (PPSSPP 1.20.3 e PC); save.bin deixou de ser zerado (ver HISTORICO.md, rodada 7).
- Ainda sem validar no PPSSPP após a rodada 7.
- Escolha de personagem, batalha e entrada por botões não foram exercitadas.
- 3653 ocorrências de `J2C_TODO` em `PORT_C` (a maioria em Bluetooth/Views Android e ferramentas de build de assets, sem uso no PSP). Sem coletor de lixo: acompanhe "heap usado" no log.

## Pendências conhecidas (texturas)
Relatado: algumas texturas aparecem incompletas e outras não rodam no port em C. **Ainda não reproduzido** (o harness só passa do título com injeção de toque, que não existe). Suspeitas, não confirmadas:
- `offscreen.c` não funciona: framebuffers (`glGenFramebuffers`/`glFramebufferTexture2D`...) não existem na camada GL.
- `GLTex_prepare` decima (pula pixels) imagens maiores que 512 px; o backend PSP usa RGBA4444 (`TEX_32BIT=0` em `gles_psp.c`).
- `StringTexture` atualiza texto recriando a textura (`GLUtils_texImage2D`) a cada flash: custo de memória/CPU, candidato a otimização com um `tex_update` no backend.

## Estado (rodada 11) — ver `projeto/DOCUMENTATION/CHANGES_rodada11.md`
- Corrigidos e testados no PC: chiado da BGM, vozes dos personagens, cursor dos menus (ball.png: aparece, move e clica).
- `assets/` agora inclui as pastas do APK (`Extra/`, `Config/`, `menu/`, `palettes/`, `Audios/`, `Store/`, `info/`, `font/`).
- PORT_C gerada só por `projeto/Tools/regen_port.py` (tradutor + `Tools/overrides`).
- Windows: ferramentas em `toolchain/` (w64devkit + Python com javalang); `projeto/Tools/build_pc.ps1`.
- EBOOT: GitHub Actions (`.github/workflows/build.yml`); **ainda não compilado com psp-gcc nem testado no PPSSPP.**
- Dados do jogo (`.pac`/`.ogg`) estão no `.gitignore`: não publique no GitHub.- Segunda parte da rodada 11: try/catch real, strings em arena, classes anônimas/lambdas com despacho virtual, layout de
  herança corrigido, backend SDL2 (PC testado; consoles via CI), vídeo PMF ligado ao jogo (não validado no PSP).