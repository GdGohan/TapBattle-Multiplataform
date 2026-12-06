# Rodada 11 — bugs do PPSSPP (BGM, vozes, ball.png), j2c reproduzível, CI

Pedido: `psp/prompt2.txt`. Ordem combinada com o usuário: primeiro os bugs vistos no PPSSPP, depois
TODOs e tradutor. Ambiente: Windows sem WSL; ferramentas instaladas dentro de `psp/toolchain`
(w64devkit i686, gcc 16.2; venv Python com `javalang`). **Não há psp-gcc nesta máquina**: o EBOOT passa a
ser compilado pelo GitHub Actions (`.github/workflows/build.yml`), que ainda não rodou.

## 1. BGM com chiado — causa e correção (media.c, platform_psp.c)
Medido no PC: a saída do mixer é idêntica bit a bit à decodificação direta do OGG (`test_mixer_quality`,
`diff_max=0`). O defeito não estava nos dados, e sim no tempo real do PSP. A thread de áudio perdia o prazo de
1024 amostras (~23 ms) porque:
1. o log gravava no Memory Stick (`fopen/fwrite/fclose`) **segurando o mutex global**, o mesmo do mixer (a cada ~500 ms);
2. o stb_vorbis lia o arquivo do Memory Stick **dentro da thread de áudio**;
3. a reamostragem usava `double` por amostra (o Allegrex só tem FPU simples: `double` é emulado);
4. o mesmo buffer de saída era reescrito enquanto o hardware ainda o lia por DMA; havia também um `calloc` por bloco.

Correções:
* trava própria do mixer (`ap_plat_audio_lock`); o log copia o buffer sob a trava e grava fora dela;
* decodificação **adiantada** num anel por voz (16384 quadros, ~370 ms) feita por uma thread própria
  (`ap_adec`, prioridade 0x16, entre a saída 0x12 e o jogo 0x20); no PC/testes ela roda dentro de `Audio_render`;
* OGG/MP3 comprimido de até 1,5 MB fica na RAM (as BGMs têm 40–510 KB): sem E/S durante a música, nem quando
  o jogo lê `.pac`; arquivos maiores continuam em streaming;
* reamostragem em ponto fixo 16.16; acumulador estático; 3 buffers de saída em rodízio;
* falta de dados num stream silencia só aquela voz, sem encerrar a faixa.

## 2. Vozes dos personagens não tocavam
Três defeitos em sequência:
1. **j2c**: `SoundEffect.this.audio_status[i] == 1` virava `self->j2c_outer == 1` e `SoundEffect.this.playVoice(i)`
   sumia: as threads de voz nunca tocavam. Corrigido no tradutor (seletores de `Outer.this`).
2. `AudioTrack_newCompat` recebia `CHANNEL_OUT_MONO` (4) e só aceitava 1/2 → `NULL` → `AudioTrack_getState(NULL)`.
   Agora as constantes `AudioFormat_*` existem, `AudioFormat_channelCount` converte e as funções aceitam `NULL`.
3. `write(byte[], off, sizeInBytes)` era passado como contagem de amostras de 16 bits (lia o dobro do array), e
   `flush()`+`stop()` cortavam o fim. Agora: `AudioTrack_writeBytes` (via `_Generic`), `flush` sem efeito enquanto
   toca e `stop` em modo STREAM termina o que foi escrito (semântica do Android).
* `o.a`/`GlobalH.isPriv` (bibliotecas só descompiladas) viraram constantes em `PORT_C/include/ext_libs.h`.
  Conferido nos dados: as vozes em `char*.pac` são WAV PCM 16 bits mono 22050 Hz (39/39 cabeçalhos).
* Teste ponta a ponta com uma voz real de `char00.pac` pelo código traduzido: `test_voice` OK.

## 3. ball.png (cursor dos menus) não aparecia
Cinco defeitos:
1. `psp/assets` não tinha as pastas do APK (`Extra/`, `Config/`, `menu/`, `palettes/`, `Audios/`, `Store/`, `info/`,
   `font/`): foram acrescentadas (sem sobrescrever nada).
2. **j2c**: `!new File(dir, n).exists()` virava `!File_new2(dir, n)` (sempre falso): nenhum arquivo de `Extra/` era
   copiado. Corrigido (seletores após `new`).
3. **j2c**: `gp.held(android.view.KeyEvent.KEYCODE_BUTTON_A)` virava `held(J2C_TODO)` = 0: ✕ nunca clicava.
   Corrigido (nomes totalmente qualificados).
4. A bolinha usa pixels de tela com origem no canto, mas o `Graphics2D` desenha numa projeção centrada
   em unidades escaladas: ela saía no canto inferior direito, quase fora da tela. Convertida (override).
5. O clique usava o ID 300, mas os menus clássicos leem `Touches[0..4]` pelos IDs 0..4: o clique não chegava
   a eles (também no Java; no Android se tocava na tela). No PSP o clique é o "primeiro dedo" (ID 0), com a mesma
   conversão de coordenadas de um toque real.
* Entrada: o toque emulado da camada só fica ligado até o jogo criar o cursor (título, que avança com toque);
  depois, só a bolinha, sempre visível (`ap_plat_has_touch()` = false no PSP). O analógico chega ao
  `GamepadInput` por `onGenericMotionEvent`.
* Verificado no harness do PC com a entrada do PSP (`HOST_NO_TOUCH=1`): título → menu principal → bolinha visível
  sobre "バトル" → clique entra na batalha; "カード・ドラゴンボール" → "ドラゴンボール" e "キャラクターカード" abrem e
  renderizam.

## 4. Cartas
Não reproduzido no PC: as telas de cartas (personagem e esferas) renderizam corretamente no harness. O harness usa
um rasterizador de software, não o backend do PSP (`gles_psp.c`: RGBA4444 swizzled, redução de imagens > 512 px).
**Pendente**: captura do PPSSPP mostrando o defeito para localizar a diferença.

## 5. Tradutor j2c.py
* `--compat` aceita caminhos do Windows (`C:\...`; separador `;`).
* Constantes indexadas dos headers: `#define Classe_NOME` e membros de `enum` (inclusive classes aninhadas:
  `Paint.Style.STROKE`, `Bitmap.Config.ARGB_8888`) e mapeamento explícito `/* j2c: Classe.campo tipo */`.
* `java_lang.h`: `Integer/Long/Short/Byte/Character/Float/Double.MIN/MAX_VALUE`, `Math.PI/E`,
  `Float.intBitsToFloat`, `Double.longBitsToDouble`, `Math.toDegrees/toRadians/hypot/signum`, `Character.is*`.
* Aritmética com um lado `float/double` não vira mais `(intptr_t)` (era divisão inteira em `atan2*180/PI` do Controller).
* Promoção numérica binária do Java (JLS 5.6.2) no tipo do resultado.
* Sobrecargas buscadas subindo a hierarquia (`FileOutputStream.write` → `OutputStream_writeArray`) com o receptor
  convertido para a classe-base; `write(int)` × `write(byte[])` decidido pelo tipo.
* Convenção `(array, offset)` das APIs GL do Java (`glGenTextures(1, tex, 0)`).
* Removidos de `normalize_generated` os remendos que reintroduziam bugs: `Utility_InttoString` sem largura
  (bug da rodada 8) e `SoundEffect_load` sem SoundPool; e o do `audioThread`, que ficou obsoleto.
* Testes: `Tools/test_j2c_regressions.py` com 12 testes (3 novos para esta rodada), todos OK.

## 6. PORT_C reproduzível (JAVA → j2c.py → PORT_C)
* `Tools/regen_port.py`: j2c → runtime (`Tools/templates`, agora a fonte única de `j2c_runtime.h`,
  `j2c_memory.*`, `j2c_sjis.c`) → `patch_psp_network.py` → `port_overrides.py apply` → censo de TODOs.
* `Tools/overrides/`: as correções manuais da PORT_C antiga viraram adaptações explícitas por função
  (187 funções, classificadas por `port_classify.py`) e `edits.json` para prelúdios/campos/protótipos.
  Ver `Tools/overrides/README.md`.
* A PORT_C atual é exatamente a saída de `regen_port.py` (verificado: 0 funções e 0 arquivos divergentes).
  Backup da versão anterior: `projeto/PORT_C.bak-20261130-151402`.

## 7. TODOs (`J2C_TODO` no código)
| | quantidade |
|---|---|
| PORT_C da rodada 10 | 3.696 |
| PORT_C atual | 3.482 |
| resolvidos | 214 (líquido) |

Maiores grupos restantes: try/catch (856), métodos de objeto sem tipo (544), métodos de objetos externos (462),
`new` de classes externas (308), classes anônimas (194). Ver `TODO.md`.

## 8. Testes executados (PC, w64devkit)
* `tcb_host.exe` compila com a PORT_C regenerada; `HOST_AUDIO_TEST`: tudo OK.
* `test_mixer_quality` (bgm_00/03/09): saída idêntica à referência, CPU do mixer 0,6–0,8% de tempo real no PC.
* `test_audiotrack`: 15 verificações OK. `test_voice` (voz real de char00.pac): OK.
* Fluxo do jogo com entrada do PSP: título → menu → batalha / menu de cartas (capturas conferidas).

## 9. Não verificado
* **Compilação com psp-gcc** (nem `platform_psp.c` novo, nem o `_Generic` em `android_media.h`): depende do CI.
* Comportamento no PPSSPP/PSP real do novo áudio (prioridades, 3 buffers, thread de decodificação).
* Cartas no backend do PSP.

## 10. Segunda parte (pendências do prompt2) — exceções, strings, classes anônimas, herança

### try/catch/finally/throw reais (`Tools/templates/j2c_except.{h,c}`)
* Quadros com `setjmp`/`longjmp` por thread; hierarquia das exceções da JDK usadas pelo jogo (IDs negativos).
* O que lança no runtime C: `throw` do Java; `Integer/Long/Float/Double.parseX` (`NumberFormatException`); abrir
  arquivo/asset inexistente (`FileNotFoundException`: `FileInputStream`, `FileReader`, `AssetManager.open/openFd`).
  Sem nenhum `try` que capture, o shim segue o caminho antigo (NULL/0): o que funcionava continua funcionando.
* Análise no tradutor (`throw_sites`/`analyze_throws`, ponto fixo no grafo de chamadas): só os `try` cujo corpo pode
  lançar viram `setjmp` (422); nos outros (446) o `catch` é inalcançável no C e sai com justificativa, sem TODO.
* `return`/`break`/`continue` de dentro do `try` desempilham os quadros e rodam os `finally` (como o Java).
* `volatile` só nas variáveis modificadas dentro de `try` real (regra do C11 7.13.2.1); `Game3` caiu de 27 para 6.
* Não emulado: `NullPointerException`/`ArrayIndexOutOfBoundsException` implícitas.
* Teste: `test/test_except.c` (aninhamento, finally, relançamento, não capturada, parseInt) OK.

### Strings temporárias (`j2c_strings.c`)
* Antes: anel de 16 buffers de 512 B **por arquivo .c** (~2 MB de RAM), cortava textos longos e era sobrescrito após
  16 concatenações. Achado real: `Utility.copyAsset` (recursivo) gravava `Config/select/elements/back_base2.png/elements.ini`.
* Agora: arena por quadro na thread principal (liberada em `J2C_str_frame_end()`), heap nas outras threads, tamanho
  exato; o tradutor envolve com `J2C_strkeep` toda String guardada em campo/static/array/coleção.
* Verificado: `base/assets/Config/select/*.ini` agora são copiados nos lugares certos.

### Classes anônimas, lambdas e despacho virtual
* 327 classes geradas (`Outer_anonN`, `Outer_lambdaN`); locais capturados viram campos; `this` externo em `j2c_outer`
  (vários níveis).
* Despacho virtual `j2c_virt_<metodo>_<n>` (switch no `__cls`) para chamadas por interface e métodos sobrescritos
  (227 métodos sobrescritos tinham chamada estática errada).
* Trampolins `j2c_tramp_<Callback>_<metodo>_<n>` ligam objetos Java aos callbacks `(fn, void *user)` da camada:
  `new Thread(r)`, `Handler.post(r)`, `setOnClickListener`, `Timer.schedule`, listeners do `MediaPlayer`...
* Teste do tradutor para captura, lambda, chamada por interface e sobrescrita: OK (14/14).

### Herança: layout de struct
* Subclasses não tinham `__cls`: todos os campos herdados ficavam 4 bytes deslocados quando um método da base recebia a
  subclasse (ex.: `AndroidGLModelWithTransform`). Agora `__cls` sempre primeiro, campos herdados na ordem da base.

### Outros
* `J2CMap_put` devolve o valor anterior; auto-unboxing em contas/atribuições/casts; tipos só usados em locais/casts
  ganham typedef; `Message` (ponteiro no Java, valor na camada); `Handler.removeCallbacksAndMessages(token)`.
* Build incremental: `regen_port.py` só regrava arquivos alterados; Makefiles com `-MMD -MP` (dependências de headers).
  Achado: sem isso o incremental usava objetos com o layout antigo e o jogo caía no boot.

### Censo
| | J2C_TODO |
|---|---|
| rodada 10 | 3.696 |
| após a 1ª parte | 3.482 |
| após try/catch | 2.645 |
| após anônimas (corpo de 327 classes agora traduzido) | 2.839 |

O aumento final é esperado: cada classe anônima era 1 TODO no lugar de todo o seu corpo; agora o corpo é traduzido e
os pontos pendentes de dentro dele aparecem. O grupo "classe anônima" zerou.

### Vídeo (VideoView/PMF) — não concluído
* `game_video.c` (regras do `Video.dac`) e o leitor PMF existem, mas a decodificação `sceMpeg` nunca foi escrita e não há
  como testá-la sem PSP/PPSSPP. O pacote do usuário não tem vídeos (só `Config/Video.dac`). Fica pendente.
## 11. Multiplataforma (SDL2) e vídeo — decisões do usuário: "backend SDL2 + CI" e "vídeo validado pelo CI + teste no PPSSPP"

### Backend SDL2
* `src/gles_soft.c` (+ `.h`): rasterizador de software extraído de `test/host_game.c`, agora da camada.
* `src/game_boot.c` (+ `.h`): inicialização e quadro do jogo para plataformas não-PSP (`TCB_boot`, `TCB_frame`, `TCB_touch`).
* `src/sdl_main.c` (`-DAP_SDL`): janela com proporção, teclado, controle (botões + analógico), mouse/toque, áudio SDL,
  laço compatível com Emscripten, `TCB_ROOT`/`TCB_DEFAULT_ROOT`, capturas para teste (`TCB_SHOT_DIR`).
* `Makefile.sdl`: PC (`sdl2-config`), Windows (`MINGW=1 SDL2=...`), Emscripten (`EMSCRIPTEN=1`, `ASSETS_DIR`/`FONT` opcionais).
* `projeto/platforms/<plataforma>/`: ícones/splash de exemplo no formato de cada uma (gerados por
  `Tools/make_platform_assets.py` a partir do ICON0/PIC1 do PSP) + README; CMake de Vita (VPK) e Switch (NRO).
* CI (`.github/workflows/build.yml`): Windows, Linux, macOS, HTML5, Vita e Switch (experimentais, `continue-on-error`).
* **Testado aqui**: `tcb_sdl.exe` (Windows, SDL2 2.30.9, i686) compila e roda o jogo (capturas com
  `SDL_VIDEODRIVER=dummy`: título animado, ~43 fps só com o rasterizador por software).
* **Não testado**: Linux/macOS 64 bits (o código traduzido foi validado só em 32 bits), HTML5 (pthreads/ASYNCIFY),
  Vita, Switch, Wii U (big-endian, camada não auditada), Android e iOS (sem CI; ver `platforms/*/README.md`).
* Fora de alcance (registrado): PS1 (2 MB RAM), DS (4 MB), Xbox Classic (toolchain fechada), JavaME (não executa C; seria uma adaptação do Java original a MIDP — ver UNSUPPORTED.md);
  o jogo precisa de ~33 MB no menu. PS2/PS3/PS4/Xbox 360/One: sem SDK público com SDL2 estável neste projeto.

### Vídeo (Video.dac → PMF)
* O decodificador `sceMpeg` já existia em `video_psp.c`, mas com dois erros que impediam decodificar: faltava
  `sceMpegMallocAvcEsBuf` + `sceMpegInitAu` antes de `sceMpegGetAvcAu`, e `sceMpegAvcDecode` recebia o buffer em vez de
  um ponteiro para o ponteiro do buffer. Corrigidos (e `sceMpegUnRegistStream`/`FreeAvcEsBuf` no fechamento).
* O player nunca era chamado: agora `Tools/overrides/Video.c` leva `Video.Video/VideoBG/VideoBGSE` para
  `src/tcb_video.c` → `game_video.c`; `TCB_video_frame()` roda em cada quadro e, no PSP, desenha o vídeo por cima do
  jogo na mesma lista do GU (`gles_psp_set_overlay`, chamado antes de `sceGuFinish`).
* Diferença consciente: o Java travava a thread do jogo enquanto o vídeo tocava; aqui o vídeo avança no quadro.
* **Não validado**: compilação psp-gcc (CI) e reprodução no PPSSPP. O `Video.dac` do pacote está vazio (0 regras), então
  é preciso um `.pmf` (`Tools/video_converter.py`) + regra para testar.
## 12. Primeiro CI no GitHub + crash no PPSSPP (logs.txt)
### Crash "Invalid Memory Access" (leitura de 2 bytes em 0x00002418, 2 s após o boot)
* Causa: o EBOOT foi aberto de fora do memstick (`Documents\port\TCB`) e `ms0:/PSP/GAME/TCB` não tinha `assets/`
  nem `font.ttf` (log do jogo: "sem ms0:/PSP/GAME/TCB/font.ttf"). Sem `gamedata.pac`, `TCBManajer_Init` devolve
  false, mas o boot seguia; no 1º quadro `TCBManajer_InitTicket` lê `pGameData->piGameData[4620]` com
  `piGameData == NULL` → 4620 × 2 = 0x2418 (exatamente o endereço do PPSSPP). Reproduzido no PC com uma pasta igual
  à do memstick (segfault em `TCBManajer.c:38492`, mesma pilha: onDrawFrame → Run → Game → Game1 → InitTicket).
* Correção (`src/game_main.c`, `src/platform_psp.c`): pasta do jogo = pasta do EBOOT (`argv[0]`) quando ela tem
  `assets/` (outro nome em `PSP/GAME/`, ou `umd0:` quando o PPSSPP abre um EBOOT fora do memstick); senão
  `ms0:/PSP/GAME/TCB`. O log, `pad.txt` e `emushot.txt` seguem essa pasta. Antes do jogo, confere
  `assets/gamedata.pac`/`text00.pac`; se faltarem, ou se `TCBManajer_Init` falhar, mostra a mensagem na tela de
  depuração do PSPSDK (`ap_plat_fatal`) e sai com START, em vez de ler ponteiro nulo.
* SDL2 (`src/sdl_main.c`, `src/game_boot.c`): mesma checagem, com `SDL_ShowSimpleMessageBox`. Testado no PC.
* CI: o job `psp` publica `TCB_PSP.map` (`psp-nm -n -S`) e `TCB_PSP.elf` junto do EBOOT, para traduzir os
  endereços `TCB PSP.text+OFF` dos próximos crashes do PPSSPP em nomes de função.

### sdl-macos: `sem_timedwait` não existe
* O macOS não implementa semáforos POSIX sem nome (`sem_init` → ENOSYS; não há `sem_timedwait`). `platform_host.c`
  agora implementa `ApSem` com `pthread_mutex` + `pthread_cond_timedwait` (prazo absoluto em CLOCK_REALTIME; dorme
  na condição, sem espera ativa; acordadas espúrias/EINTR só repetem o laço). Vale para Linux, macOS, mingw, Vita e
  Switch. `<semaphore.h>` removido.
* Também quebraria no macOS: `#include <malloc.h>`/`mallinfo()` no `TCBManajer.c` (vinha do override
  `edits.json`/`TCBManajer_SetLoad.c`). Trocado por `ap_plat_heap_used()` (PSP: `mallinfo`; glibc: `mallinfo`;
  demais: -1). PORT_C continua reproduzível (0 divergências).

### vita: `SDL.h: No such file or directory`
* `sdl_main.c` deve mesmo compilar no Vita (o backend do Vita é o SDL2 do vitasdk: sceGxm/sceCtrl/sceTouch/sceAudio).
  O erro era o CMake não apontar para o SDL2 do SDK: o `#include <SDL.h>` precisa de `.../include/SDL2`.
* `platforms/common.cmake`: `tcb_find_sdl2()` procura o SDL2 **do toolchain da plataforma** (pacote CMake
  `SDL2::SDL2-static`/`SDL2::SDL2`, senão `SDL.h` + `libSDL2.a` no `CMAKE_FIND_ROOT_PATH` do vitasdk) e falha com
  mensagem clara se não houver. A seleção de fontes exclui `platform_psp.c`, `platform_net_psp.c`,
  `platform_osk_psp.c`, `game_main.c`, `demo_main.c` (mesma lista no `Makefile.sdl`); `gles_psp.c`/`video_psp.c`
  ficam porque têm o caminho não-PSP. `vita/CMakeLists.txt` usa isso e caminhos absolutos para `sce_sys`.
* CI `vita`: passo que confere `SDL.h`/`libSDL2.a` do vitasdk (instala com `vdpm sdl2` se faltar). CI `switch`:
  removido o `|| true` da instalação do `switch-sdl2`.
* **Não testado aqui** (sem vitasdk/macOS no Windows): depende do próximo push.

### Windows (tcb_sdl.exe)
* "libwinpthread-1.dll inexistente": `Makefile.sdl MINGW=1` liga a winpthreads e a libgcc estaticamente
  (`-static-libgcc -Wl,-Bstatic -lpthread -Wl,-Bdynamic`). Conferido com `objdump -p`: só importa `SDL2.dll` +
  DLLs do Windows; roda com PATH limpo.
* Ícone: `platforms/windows/tcb.rc` + `tcb.ico`, compilado com `windres` no link.
* Ícones de todas as plataformas agora vêm de `projeto/ASSETS/main_icon.png` (`Tools/make_platform_assets.py
  --icon`); fundos/splash continuam do `PIC1.PNG`. O PSP mantém o `ICON0.PNG` (faixa 144x80 do XMB).

## 13. Crash de áudio no PPSSPP, toque no tcb_sdl.exe e Treinamento congelado
### PSP: "Invalid Memory Access" (escrita de 1 byte em 0x3E8) em SoundEffect_toPcm16, 49 s de jogo
* Causa real: **heap esgotado**. O log do jogo (agora na pasta do EBOOT) mostra `heap usado` subindo de 14 MB a
  50 MB e `[J2C-MEM] OOM pedido=92792 livre=65536`; `J2C_NEWARR` devolveu NULL e `toPcm16` gravou em `out[1000]`
  (0x3E8). Os `BitmapFactory: no SOI` logo antes eram o mesmo problema: o PNG das cartas não decodificava por falta
  de `malloc` (o stb_image relata o erro do último decodificador tentado). No PC não há nenhum.
* De onde vinha a memória (medido no harness, mesmo percurso, formato de textura do PSP):
  1. **Texturas duplicadas**: o Treinamento carrega `card000` nos slots 6..13 (baralho padrão), 8 texturas iguais de
     ~1 MB. `gles_core.c` agora compartilha o handle do backend entre ids GL com pixels idênticos (contagem de
     referências; seguro porque a camada não tem `glTexSubImage2D`: textura não muda depois de criada). Texturas no
     ponto do crash: **33,1 MB → 22,9 MB**; recarregar `card000` nos 8 slots passou de +8 MB para +0.
  2. **PCM dos efeitos/vozes nunca liberado**: `SoundEffect.releaseAudio` só zerava `wave[i]` (o Java tinha GC); cada
     `SoundLoad` perdia os PCM16 das vozes dos dois personagens. Agora libera; um PCM que uma voz está copiando para o
     AudioTrack naquele instante fica pendente e a própria voz o libera ao terminar (marcação sob
     `ap_plat_audio_lock`). Também liberados os temporários `WavInfo`/`oc` de `loadAudioTrack`.
  3. **`new String(byte[])`/`new String(char[])`** (`Str_fromBytesRange`/`Str_fromCharArr`) alocavam memória
     permanente; agora usam `J2C_stralloc` como as demais Strings temporárias (arena do quadro + `J2C_strkeep` do
     tradutor ao guardar).
* Sem memória mesmo assim: `toPcm16` devolve NULL e `loadAudioTrack` sai pelo mesmo retorno do `catch` do Java (-1;
  `SoundLoadImpl` descarta os sons), em vez de escrever em NULL. No Java seria `OutOfMemoryError`.
* Teste novo `test/test_sfx_mem.c` (`Tools/test_pc.sh sfxmem`): libera PCM; 1.200 cargas/liberações sem crescer;
  PCM em uso não é liberado antes da voz terminar; texturas iguais → 1 handle, liberado só na última referência.

### tcb_sdl.exe: toques não funcionavam depois do título
* `SDL_RenderSetLogicalSize` já entrega o mouse em coordenadas 480x272 e `to_game` convertia de novo: na janela
  960x544 o clique caía na metade da posição (o título aceita toque em qualquer lugar; os botões não). Mouse agora usa
  as coordenadas do SDL direto; dedo (normalizado) passa por `SDL_RenderWindowToLogical`.
* `TCB_CLICK="quadro:x:y;..."` injeta cliques pela fila do SDL (mesmo filtro dos eventos reais). Verificado:
  clique em (680,376) da janela abre o Treinamento.

### Treinamento (playmode 2) congelava (PC e PSP)
* `TCBManajer.loadMenu` caso 4 chama `TeamMode.showSizeMenu()` e espera `ExtraModes.pauseGame` cair
  (`for (mshow2...) Thread.sleep(10)`). O menu é um Dialog do Android que o port não desenha; ninguém chamava
  `ExtraModes.done()` e a thread do jogo dormia para sempre (pilha obtida com o watchdog novo do harness:
  `HOST_WATCHDOG=N` + gdb). Override `TeamMode_showSizeMenu`: sem UI, o mesmo que tocar "1 vs 1" (mesma solução já
  usada em `ExtraModes_showModeMenu`). Vale também para o Modo de Equipe (caso 1).
* Pendente: `StoryMode.showMenuSagas` tem a mesma espera, mas só é usado com `Config/StoryMode.ini` contendo
  `UseStory=true` (não existe por padrão).

### Outros
* `port_overrides.py apply` não duplica mais o `prelude` se for rodado duas vezes na mesma árvore.
* `ap_plat_heap_used()` no Windows = memória privada do processo (comparável ao log do PSP).
