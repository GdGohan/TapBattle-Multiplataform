# Tap Battle (GdGohan) — port do Android (Java) para C

<img width="1930" height="1080" alt="951 Sem Título_20261112195850" src="https://github.com/user-attachments/assets/8a3412f3-62f5-459f-b1ca-d593fcc5af1a" />

Port do jogo Tap Battle, originalmente em Java/Android, para C. O código Java é traduzido por `projeto/Tools/j2c.py`
e o resultado fica em `projeto/PORT_C/`. A camada que substitui o Android (GL, áudio, rede, UI, arquivos) fica em
`projeto/PSP/android_psp_compat/`. O mesmo C roda no PSP, no PC (SDL2) e em outras plataformas (ver a tabela abaixo).

## Estrutura

- `java/` — fontes Java do jogo (entrada do tradutor).
- `paquete_psp/` — pacote do XMB (ícones, `font.ttf`).
- `base/` — mod de conteúdo base/exemplo: `mod.ini`, `mod_icon.png` e `assets/` com os arquivos de dados de referência (antiga pasta `files/`).
- `projeto/PORT_C/` — C gerado pelo tradutor + `include/jdk_shim.h` (shim do JDK).
- `projeto/PSP/android_psp_compat/` — camada Android → plataforma (GU, áudio, rede, UI) + `test/`.
- `projeto/platforms/` — um diretório por plataforma, com o `README.md` de build de cada uma.
- `projeto/Tools/mugen_convert.py` — converte personagens de MUGEN (veja `base/assets/info/MUGEN.md`).
- `projeto/Tools/pac_tool/` — **PacTool.jar**: o PacBuilder/RealPacBuilder/PacExtractor do jogo como ferramenta
  (`build`/`pack`/`dump`/`dumpall`/`buildall`/`check`), para tratar a pasta `Dump/` do modo Dump sem abrir o jogo
  (veja `projeto/Tools/pac_tool/README.md`).
- `projeto/Tools/` — tradutor (`j2c.py`, `regen_port.py`), overrides, testes e scripts de build.
- `projeto/DOCUMENTATION/` — documentação técnica. `HISTORICO.md` registra todas as rodadas.
- `NOVIDADES.md` — tudo o que esta versão tem a mais que o jogo de 2013.
- `docs/` — site do projeto (abra `docs/index.html`; para publicar, ative o GitHub Pages na pasta `docs`).
- `.github/workflows/build.yml` — CI: compila cada plataforma.

**Não versionado** (ver `.gitignore`): os dados do jogo (`assets/**/*.pac`, `*.ogg`, `*.mp3`, `assets/Audios/`) e o
APK desempacotado. Eles são direitos autorais; o CI não precisa deles.

## Plataformas

| Plataforma | Estado | Como compilar |
|---|---|---|
| PSP (EBOOT) | principal; não validado no PPSSPP desde a rodada 11 | `make` em `projeto/PSP/android_psp_compat` |
| PC — Linux, macOS, Windows (SDL2) | o autor testou o backend SDL2 no PC | `platforms/linux`, `platforms/macos`, `platforms/windows` |
| Android (APK) | experimental (CI) | `platforms/android/assemble.sh` |
| HTML5 | experimental (CI) | `platforms/html5` |
| iOS (SDL2) | experimental; iPhone 5s em diante. iPhone 4 a 5c: build de 32 bits compila, sem teste em aparelho | `platforms/ios` |
| iOS 3.1 em diante, armv7 | novo; testado só no PC | `platforms/ios3` |
| Raspberry Pi e portáteis com Linux ARM | novo; só compila no CI | `platforms/linux-arm` |
| JavaME (celulares antigos) | versão reduzida; testada só no PC | `platforms/javame` |
| JavaME com M3G | o jogo original de 2013; testado só no PC | `platforms/javame-m3g` |
| 3DS, Switch, Wii U, Vita, PS2, Dreamcast | experimental (CI, `continue-on-error`) | ver o README de cada um |

Os alvos marcados como experimentais compilam no CI, mas nenhum foi validado em hardware ou emulador.

### Celulares com Java (JavaME)

As duas versões ficam fora do pipeline C e levam os dados do jogo dentro do `.jar`. Ambas foram testadas só no PC.

| | `platforms/javame-m3g` | `platforms/javame` |
|---|---|---|
| O que é | o Java original de 2013, desenhado com M3G | versão reduzida, escrita à parte |
| Celular | MIDP 2.0 ou 2.1 com M3G (JSR-184), de preferência topo de linha | MIDP 2.0 e CLDC 1.1 |
| Tamanho | 5,6 MB (6,4 MB com as cartas) | 645, 404 ou 231 KB, conforme a tela |
| Modos | arcade de 2013, Torneio, Mission 100 e dois jogadores | arcade, Versus, treino e dois jogadores |
| Música | as 17 músicas em MIDI | a música da luta (`bgm_03`) em MIDI |
| Não tem | loja e jogo pela internet | cartas, história, loja e transformações |
| Artefato do CI | `TCB-JavaME-M3G` | `TCB-JavaME` |

O job `javame` sempre compila e verifica o código das duas. Os `.jar` só saem com a entrada `assets_zip_url`.
Como montar e jogar no PC: `projeto/platforms/javame-m3g/README.md` e `projeto/platforms/javame/README.md`.

**Mods com o Dump do jogo:** as duas versões também aceitam um mod que traga só a pasta `Dump/` (o texto-fonte que o modo
Dump grava), sem `.pac` pronto. O job `javame` compila o `PacTool.jar` (`projeto/Tools/pac_tool/build.py`) e os montadores
transformam `Dump/<pack>/` em `.pac` antes de gerar os recursos; com `--mod-assets`, `Mods/<id>/assets/Dump/...` entra do
mesmo jeito. Sem o jar, só Dump já binário é aceito.

**Mods só com `.pac`:** nada muda — um mod que traz os `.pac` direto em `assets/` (sem `Dump/`) continua sendo lido como
está, sem o jar. Dá para misturar: packs prontos em `.pac` e outros em `Dump/`, no mesmo mod. Se o mesmo pack vier nos dois
formatos, vale o `Dump/` (como no jogo), com um aviso.

## Controles

| Ação | PC (teclado) | PSP | Controle (demais ports) |
|---|---|---|---|
| Mover o lutador ou o cursor dos menus | setas | direcional | direcional ou analógico |
| Tocar nos menus, onde está o cursor ou o mouse | `Z` | X | A |
| Ataque | `Z` | X | A |
| Ki | `X` | bola | B |
| Especiais | `A`, `S`, `W` | quadrado, triângulo, R | X, Y, R |
| Tocar no ícone do personagem (raiva; troca no modo equipe) | `Q` | L | L |
| Pausa | `Enter` | START | START |

Na colisão dos personagens, o botão de ataque acerta os painéis verdes e o de ki, os vermelhos. Se só houver painéis de um tipo na tela, os
dois botões valem. `A`/quadrado funciona como ataque, e `S`/triângulo como ki.

Só no PC: `F1` a `F4` escolhem a escala, `F5` a deixa automática, `F6` troca a câmera, `F7` troca o VR, `F8` troca a arena no mundo, `F11` ou `Alt+Enter` liga a tela cheia
sem borda e `Esc` sai.

A câmera no cenário da luta, a arena no mundo (giroscópio ou acelerômetro) e os modos VR estão em [`projeto/platforms/CAMERA_VR.md`](projeto/platforms/CAMERA_VR.md).

## Telas que mudam nos ports

- **Sala de música:** lista os `bgm_XX.ogg` da pasta `assets/`. Toque numa música para ouvir e de novo para parar. As imagens dela e da loja são criadas na
  pasta de dados quando faltam (menos no PS2 e no Dreamcast); para trocar uma, substitua o arquivo.
- **Cenário e música da luta:** iguais aos do Android. No PC: setas, `Enter` ou `Z` confirma, `Esc` ou `X` volta.
- **3DS:** os menus aparecem nas duas telas. Na luta, o controle por toque usa só a de baixo e o gamepad só a de cima.
- **Loja:** desbloqueia personagens e cartas com Zeni e dá o bônus diário. Nomes e preços vêm de `Store/*.txt`.
- **Loja online** (dentro da loja): baixa personagens do catálogo de `Store/link.txt` (vazio = catálogo padrão) para a pasta de dados; depois é só
  desbloquear na loja. Existe no PC, Android e iOS.
- **Banner do menu** (`Config/news.ini`): baixado da internet no PC, Android, iOS e navegador. PSP, 3DS, Vita, Switch, Wii U, PS2 e Dreamcast não baixam:
  mostram o `Config/news.png`, se você o copiar para lá. No PC, o último banner baixado fica nesse arquivo e aparece sem internet. Com o
  `news.ini` vazio não há banner.
- **Eventos** (`Config/Events.ini`): um evento fica "indisponível" fora do período, com data inválida, sem oponentes ou quando pede um personagem ou
  cenário que não está nos dados do jogo.

## Onde cada port procura os dados do jogo

Em todas as plataformas a pasta de dados deve conter `assets/` (com `gamedata.pac`, `text00.pac`, `back*.pac`, `bobj*.pac`, `char*.pac`, `*.ogg`...)
e o `font.ttf` ao lado dela. Configurações, saves e downloads ficam na própria `assets/`. Se já existir uma
pasta `files/` (instalações antigas), ela continua em uso; para juntar as duas, copie o conteúdo de `files/` para `assets/` e apague `files/`.
Ao atualizar os dados, não sobrescreva `assets/Config` nem `assets/save.bin`. Nas versões SDL, `--root=PASTA` ou a
variável `TCB_ROOT` valem sempre e têm prioridade sobre o que está abaixo. Cada tentativa aparece no log como `[root] ...`.

| Plataforma | Onde procura (em ordem) |
|---|---|
| PSP | a pasta do `EBOOT.PBP` (se tiver `assets/`); senão `ms0:/PSP/GAME/TCB/` |
| PC — Windows, Linux, macOS | a pasta do executável (`SDL_GetBasePath`) |
| Android | `Android/data/com.gdgohan.tapbattle.port/files/` (sem permissão); depois `Documents/TapBattle`, `/storage/emulated/0/TapBattle` e os equivalentes em `/sdcard` (pede permissão de armazenamento; o APK usa `targetSdkVersion 28` para manter esse acesso no Android 11+) |
| iOS | pasta Documents do app (acessível por Arquivos/iTunes) |
| HTML5 | sistema de arquivos virtual: `/assets` e `/font.ttf`, empacotados em `tcb.data` pela CI (artefato `TCB-HTML5-DATA`) |
| PS2 | pasta do próprio ELF (e a subpasta `TapBattle/`), depois `mass:/TapBattle`, `mass:`, `host:/TapBattle`, `host:`, `mc0:/TapBattle`, `mc1:/TapBattle`, `cdrom0:/TapBattle`, `cdrom0:`, `hdd0:/TapBattle`; cai em `mass:/TapBattle`. Detalhes e a limitação de ISO em `projeto/platforms/ps2/README.md` |
| Dreamcast | `/cd` |
| 3DS | `sdmc:/3ds/TapBattle` |
| Switch | `sdmc:/switch/TapBattle` |
| Wii U | `fs:/vol/external01/wiiu/apps/TapBattle`; depois varre `<cartao>/*/apps/*/assets/gamedata.pac` (o `[root]` do `log.txt` mostra cada tentativa; o log vai para `wiiu/apps/TapBattle/log.txt` ou `<cartao>/tapbattle_log.txt`) |
| Vita | `ux0:data/TapBattle` |

A CI pode baixar um zip dos dados (entrada `assets_zip_url`) e gerar versões convertidas para cada família (`TCB-assets-psp`, `-lowmem`, `-web`);
o `font.ttf` do repositório é usado se o zip não trouxer a fonte. Se faltar `assets/gamedata.pac`, o jogo mostra a pasta que tentou
(janela de erro; no PS2, tela vermelha).

## Build PSP

Requer pspdev (psp-gcc 15.x, `psp-fixup-imports`):

    cd projeto/PSP/android_psp_compat && make NO_FIXUP_IMPORTS=0

Copie `EBOOT.PBP` para `ms0:/PSP/GAME/TCB/` (no PPSSPP: `~/.config/ppsspp/PSP/GAME/TCB/`). Os dados do jogo vão em
`ms0:/PSP/GAME/TCB/assets/`. O log fica em `ms0:/PSP/GAME/TCB/log.txt`. O pico de heap até o título é de cerca de 37 MB,
então o PSP precisa de 32 MB ou mais de RAM (PSP-2000 ou superior, ou PPSSPP).

## Depuração no PC

O mesmo C roda em 32 bits com um rasterizador por software que salva `.ppm` (sem janela, áudio ou entrada):

    cd projeto/PSP/android_psp_compat
    make -f Makefile.game_host            # precisa de gcc-multilib; use SAN= para sem ASan
    HOST_ROOT=/pasta/com/assets HOST_FRAMES=900 HOST_SHOT_EVERY=100 ./tcb_host

Variáveis: `HOST_SHOT_DIR`, `HOST_DUMP_TEX=1` (salva texturas sobre magenta), `HOST_TRACE_GL=<quadro>`,
`HOST_TRACE_STATE=1`, `HOST_LOCALE`.

Testes: `projeto/Tools/test_j2c_regressions.py` (tradutor, precisa de `javalang`) e
`projeto/PSP/android_psp_compat/test/test_io.c` (I/O do shim).

## Estado atual

- **Rodada 13** (ver `projeto/CHANGES_rodada13.md`): **PacTool.jar** (PacBuilder/PacExtractor sem Android) para os
  montadores JavaME tratarem mods com a pasta `Dump/`; correção do modo Dump (compila sempre antes de abrir o Dump e
  confere o BIN inteiro antes de gravar texto detalhado; se não bater, usa `$RAW`); `memset_pattern16` no link do iOS 3.
- **Rodada 12** (ver `projeto/CHANGES_rodada12.md`): correção da extração de assets (cursor `ball.png`),
  guarda de frames de efeito ausentes, correções de compilação no Android (NDK) e no Dreamcast (KOS), e a matriz
  de OpenGL ES 2 / ES 1.1 no CI do Linux. **Nada disso foi validado em hardware ou emulador.**
- **Rodada 11** (ver `projeto/DOCUMENTATION/CHANGES_rodada11.md`): chiado da BGM, vozes dos personagens e cursor dos menus
  corrigidos e testados no PC.
- Pendências conhecidas: diálogos do `WifiSearch` (rede local), o `j2c.py` ainda gera código com `J2C_TODO` (cerca de 1.800
  ocorrências no `PORT_C`, a maioria em Bluetooth, views do Android e ferramentas de build de assets, sem uso no PSP),
  e a batalha no PSP, que ainda trava (suspeita: efeitos de cenário, ver `CHANGES_rodada12.md`).
- Sem coletor de lixo: acompanhe o "heap usado" no log.

## Histórico

- `projeto/DOCUMENTATION/HISTORICO.md` — todas as rodadas, em ordem.
- `projeto/CHANGES_rodada11.md` — changelog da rodada 11 com caminhos de arquivo (pasta da raiz do projeto).
- `projeto/DOCUMENTATION/CHANGES_rodada*.md` — changelogs de cada rodada na documentação.

## Wii (experimental)

Port novo, ainda não executado: veja [`projeto/platforms/wii/README.md`](projeto/platforms/wii/README.md).
