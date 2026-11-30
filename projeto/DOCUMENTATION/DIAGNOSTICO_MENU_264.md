# Diagnóstico: lentidão no menu principal (case 264) — port C

## Resultado
| Ambiente | Antes | Depois |
|---|---|---|
| PSP (PPSSPP 1.20.4, EBOOT com profiler) — menu | **3,4 fps** (294,9 ms/quadro; 287 ms no `TCBManajer_Run`) | **~59 fps** (16,9 ms/quadro; 0,8 ms no `Run`) |
| PC (host, rasterizador por software, -O2) — menu | ~38 ms/quadro (-O1) | ~5,5 ms/quadro (~180 fps sem limitador) |

## Causa raiz (comprovada por medição)
`NewsData_drawBanner()` é chamada dentro do laço de objetos de `TCBManajer_DrawExec` (≈29 vezes por quadro no menu).
Quando `NewsData_news == NULL` ela chama `NewsData_createNews()` **toda vez**, que reabre `Config/news.ini`
e tenta ler a URL remota. No Java original a falha era instantânea (exceção de rede); no port a tentativa custa ~10 ms
no PSP, e 29 × 10 ms ≈ 289 ms por quadro. No PSP offline `news` nunca deixa de ser NULL, então o custo era permanente
e independia de interação.

Cadeia medida (ms/quadro no PSP, menu): Run 286,7 → DrawFn 286,6 → DrawExec 286,6 → laço de objetos 286,5 →
`NewsData_drawBanner` **288,9** (sprites 0,34; GPU 0,02; texturas 0; ordenação 0,02; estados do jogo 0,04).

## Correção
`PORT_C/NewsData.c`: sem notícias, `createNews()` só é tentada de novo a cada 18000 quadros (~5 min); com notícias o
comportamento é idêntico ao Java. A primeira tentativa registra o custo no log (`[news] createNews: ... em X ms`).

## Hipóteses testadas
| Hipótese | Resultado |
|---|---|
| Falta de GC / fragmentação | **Não é a causa.** Memória estável, 0 alocações novas relevantes no menu. Nenhum GC foi implementado. |
| Vazamento de memória | **Existia, mas pequeno** (iteradores `J2CList_iter` de `onDrawFrame` nunca liberados, 1 bloco/quadro, 8 B). Corrigido (`J2CIter_free`): `alloc/f = free/f`, blocos vivos constantes. |
| `Utility_GIFtex` crescendo (Iterator.remove era TODO) | **Refutada** (0 entradas). `J2CIter_remove` implementado mesmo assim, como no Java. |
| Chamadas GL / criação de texturas / offscreen | Refutada (0,02 / 0 / 0 ms). |
| Lógica do `case 264` | Refutada (~0 ms): tradução fiel do Java. |
| Rasterizador do PC | **Causa da lentidão no PC** (99,5% do tempo; só existe no harness de teste, não no PSP). Caminho inteiro rápido adicionado. |

## Instrumentação (PC e PSP)
`include/ap_prof.h` + `src/prof.c`: a cada 120 quadros (600 no .exe) grava no log (`log.txt` no PSP, stderr no PC):
fps, tempo de quadro (médio/máx), input, looper, anim (GIF/APNG/vídeo), `TCBManajer_Run`, onDrawFrame, glEnd (inclui vsync),
tempo de submissão GPU, texturas criadas/tempo, DrawFn/DrawExec/Graphics2D/offscreen, fases do NewMenu, top-3 estados (md),
alocações/liberações/bytes por quadro, blocos vivos, heap, pico, memória livre do PSP. Desligável com `-DAP_PROF_OFF`.
`pad.txt` (opcional, em `ms0:/PSP/GAME/TCB/`) injeta botões por intervalo de quadros para testes no PPSSPP, ex.:
`560-566:CROSS;640-646:CROSS`.

## Arquivos modificados
- `PORT_C/NewsData.c` (correção principal), `PORT_C/AndroidGLRender.c` (iteradores, `Iterator.remove`, medições),
  `PORT_C/j2c_runtime.h` (`J2CIter_free`/`J2CIter_remove`), `PORT_C/j2c_memory.[ch]` (contadores),
  `PORT_C/TCBManajer.c` (medições em Game/Draw/DrawExec/NewMenu).
- Novos: `PSP/android_psp_compat/include/ap_prof.h`, `src/prof.c`, `Makefile.win`.
- Alterados: `src/gles_core.c`, `src/game_main.c`, `src/platform_psp.c` (pad.txt), `test/host_game.c` (caminho rápido
  do rasterizador, chdir para a pasta do .exe), `Makefile`, `Makefile.game_host`.

## Limitações
- Números do PSP vêm do PPSSPP com renderização por software: valem como proporção, não como fps absoluto em hardware real.
- `tcb_pc.exe` compilou (mingw-w64, 32 bits, estático) mas **não foi executado**: o Wine do ambiente de build não funciona.
  O núcleo do jogo e o rasterizador são os mesmos do build de PC testado no Linux; a janela/teclado/som (win_layer.h) não foram testados.
