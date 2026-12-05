# Rodada 12 - crash ao iniciar a batalha, memória de texturas e TODOs do tradutor

Os caminhos seguem a árvore do projeto (copie por cima). `PORT_C` foi regerado por `Tools/regen_port.py`.

## Causa do crash de "acesso à memória" ao começar a batalha (reproduzida no PC, não era o back*.pac)
`ComboEngine_loadButtons` desreferenciava `0x40000000` (o valor de `Z` do `Map<String,Integer>`): o tradutor gravava o int cru
como ponteiro no `put`, e a leitura (`intValue`) fazia `J2C_unbox_i`, que desreferencia. Mesma classe de erro em:
- `Integer.valueOf` (virava `J2C_TODO`), `List<Integer>.contains/indexOf/remove`, `Set.add` (não deduplicava);
- chaves `String`/`Integer` de `Map` comparadas por **ponteiro** (`map.get("A")` nunca achava);
- `list.add(Integer.valueOf(x))` embrulhava duas vezes.

Correção em `Tools/j2c.py` + `Tools/templates/j2c_runtime.h`: `J2C_K_*` (igualdade por tipo), `J2CMap_putK`, `J2CList_*K`,
`J2CList_addUniqueK`, boxing só quando o argumento é primitivo, busca sem alocar (compound literal).

## Memória de texturas (PSP)
Ao carregar o oponente (`char01.pac`: 233 PNGs) as texturas passavam de **95 MB** em RGBA4444 (PSP: ~40 MB úteis) -> `malloc` falhava.
`gles_core.c`: recorte do alfa (UV corrigido em `submit()` via `Tex.su/sv/ou/ov`) + CLUT8 (median-cut sobre RGBA4444) para sprites
grandes com transparência; opacas ficam em 4444 até 14 MB. `gles_psp.c`: `GU_PSM_T8` + `sceGuClutLoad`, swizzle 8 bpp.
`GLBackend.compact` liga isso (PSP e backend de software). Medido no host: 95,8 MB -> 30,4 MB no início da batalha.

## TODOs do tradutor
2838 -> 2564 (`Tools/todo_census.py`). Novos: `String.replaceAll/replaceFirst/matches` (`j2c_regex.c`: `\s \d \w`, classes, `* + ?`, `^ $`, `(?i)`),
`compareToIgnoreCase`, `Character.isWhitespace/isDigit/isLetter/...`, `Integer.toHexString/numberOfLeadingZeros/compare`, `Float/Double.compare/isNaN/*Bits`.
Regex fora do subconjunto (grupos, `|`, `{n,m}`) devolve a string igual e registra um aviso.

## Não verificado
- **Nada foi compilado com psp-gcc nem rodado no PPSSPP** (`gles_psp.c` com CLUT8 só compila no Actions).
- Ainda no PC: o stage 7 que o `char01` pede (`back08/bobj08.pac`) não existe nos assets (só back00-03/bobj00-04): a batalha falha lá.
  No PC (sem checagem de ponteiro nulo) vira SIGSEGV em `TCBManajer_Game17`; no Java seria exceção capturada. Falta fallback de stage.
- CLUT8 é com perda (256 cores): confira o visual dos sprites no PPSSPP; `TEX_LOSSLESS_BUDGET`/regra `transparent` em `gles_core.c`.
- Restam em `PORT_C`: `String.format`, `Arrays.sort`/`List.sort`, `entrySet`, ~680 "método de objeto sem tipo", classes externas Android.

## Adendo (2ª parte)
- Novos no tradutor: `String.valueOf/format` (`Str_format`), `Collections.sort`/`Arrays.sort` estáveis com Comparator anônimo (`j2c_sort.c`, antes a chamada era descartada: combos e catálogos ficavam sem ordenar).
- Testado no PC (harness): `char00xchar01`, `char01xchar00`, `char02xchar03` rodam ~1500 quadros de batalha sem crash, com sprites e HUD corretos.
- Não testado: demais personagens (`char04+`), modos extras/story, vídeo, rede.

## Adendo (3ª parte) - XML, UI, NewMenu
- **DOM XML** (`jdk_xml.h` + `Tools/templates/j2c_xml.c`): `DocumentBuilder/Element/NodeList` para o `XMLBattleAnimationEngine`; `instanceof Element` -> `Element_isElement`. Removidos os 4 overrides congelados desse arquivo (a tradução nova tem 19 TODOs, antes 73).
- **Bug do tradutor**: só o 1º protótipo de cada linha dos headers era indexado (`SeekBar_setMax(...); SeekBar_setProgress(...)`), gerando "API externa sem esse método". Agora indexa todos.
- `new LayoutParams(w,h[,gravity|weight])` -> `LayoutParams_newA/G/W`; constantes `MATCH_PARENT/WRAP_CONTENT` (inclusive `FrameLayout.LayoutParams.X`); campos `leftMargin/topMargin/...`; structs anônimas indexadas; `getDisplayMetrics()` -> `ap_displayMetrics()`.
- **Classes aninhadas homônimas** (`MenuKit.Entry` x `NewMenu.Entry`): o tradutor resolve pelo arquivo em tradução (`byname`/`resolve_ambiguous`). `NewMenu.c`: 69 -> 16 TODOs.
- TODOs totais: 2838 -> ~2300.
- **Cuidado ao podar overrides**: tentei remover overrides "sem sinal de edição manual" e o jogo travou (ExtraModes_show*, PreBattle_run... têm correção manual sem os padrões do `port_classify.py`). Foram restaurados; só os 4 do XML ficaram removidos.
- Testado no PC: batalha completa (7600 quadros) como antes. Não testado: story mode, modos extras, XML de animação (precisa de `Config/xml/`), PSP/PPSSPP.

## Adendo (4ª parte) - Story/Extra modes, camada de UI e plataformas
- **Story/Extra modes**: `StoryMode` 49->4 TODOs, `ExtraModes` 55->11. Tradutor: resolução de campo de classe externa em qualquer nível (anônima
  dentro de anônima), `Collections/Arrays.sort`, constantes (`ScaleType`, `WindowManager.LayoutParams`, `View.SYSTEM_UI_FLAG_*`, `Build.VERSION`, `Theme_*`),
  `array.clone()`, `new RectF(...)`, `BitmapFactory.Options`, `InputStreamReader`, campos `int a, b;` de structs, `LayoutParams.leftMargin` etc.
  Overrides `ExtraModes_show*` passaram a criar os Runnable reais (`ExtraModes_anon3/12/15_new`).
- **Camada de UI** (`android_ui.h`, `ui_root.c`, `ui_view.c`): `Window` (flags), `Dialog_getWindow/setOnKeyListener` (chamado no BACK/B),
  `View_setSystemUiVisibility`, `VideoView` (o PSP não decodifica mp4: avisa "concluído" no laço seguinte para o fluxo seguir).
- **Plataformas** (`projeto/platforms`): novos `wiiu`, `3ds`, `ps2`, `dreamcast` (build) e `android/assemble.sh` (Gradle+NDK), `ios/CMakeLists.txt` (Xcode, sem assinatura);
  `.github/workflows/build.yml` ganhou os jobs `android`, `ios`, `wiiu`, `n3ds`, `ps2`, `dreamcast` (experimentais).
- **Correções de CI**: Vita (`stdc++` + `--allow-multiple-definition` por causa do libvitaGL), macOS (`-Wl,-U,_ap_plat_log_flush`), host (passo de
  reprodutibilidade só roda se existir `java/`).
- Total de TODOs: 2838 -> 1877. **Nada disso foi validado nos SDKs de console** (só compilação no PC); os jobs novos podem precisar de ajuste de pacote/versão.

## Adendo (5ª parte) - vídeo, SDL 1.2 e baixo consumo
- **VideoView**: usa o `VideoPlayer` real. PSP: PMF equivalente (`x.mp4` -> `x.pmf`) pelo sceMpeg, desenhado como overlay do GU. SDL: mp4 pelo FFmpeg
  (`video_ffmpeg.c`, `-DTCB_FFMPEG`, thread própria; áudio pelo AudioTrack), blit no framebuffer do rasterizador. Sem decodificador/arquivo: onError (ou onCompletion).
  `VideoView_tick()` roda 1x por quadro em `TCB_video_frame()`. **Não testado com vídeo real** (só compilação no PC sem FFmpeg).
- **Rasterizador (`gles_soft.c`)** guarda texturas CLUT8 como índices + paleta (1 byte/pixel): menos RAM em todas as plataformas SDL; batalha idêntica no PC.
- **`TCB_LOWMEM`**: CLUT8 em todo sprite/fundo >= 32x32. PS2 liga por padrão no CMake; Dreamcast no Makefile.
- **Dreamcast**: `sdl12_compat.h` + `#ifdef TCB_SDL12` em `sdl_main.c` (tela 640x480 RGB565, joystick). **Não compilado** (sem KOS aqui).
- **CI**: sdl-linux/sdl-macos agora compilam com `FFMPEG=1`.

## Adendo (6ª parte) - .pac sob demanda, FFmpeg embutido, workflow
- **`.pac` em fluxo**: `GameData_Init2` (override) lê a tabela e **uma entrada por vez** (mini-pac de 1 entrada → `GameData_InitNoDispose`, cópia do `Init__0`
  sem o `Dispose` inicial), em vez de carregar o arquivo inteiro (`char01.pac` = 10 MB). Zip, criptografado ("gdgohan") e modo dump seguem o caminho antigo.
  `Tools/make_stream_override.py` regera `GameData_InitNoDispose/initStream/openPacStream/Init2` a partir do `GameData.c` gerado (rode se mudar `GameData.java`).
  Medido no host (já com a paleta no rasterizador): heap após carregar o char01 ~113 MB → ~44 MB; batalha idêntica (121769 draws).
- **FFmpeg embutido** (`platforms/ffmpeg/`): build mínimo estático por plataforma (Linux/macOS/Windows/Android/iOS; consoles em melhor esforço) e fallback
  "sem FFmpeg" (VideoView pula o vídeo). `Makefile.sdl FF_PREFIX=`, `common.cmake -DFF_PREFIX=`, `assemble.sh FF_ROOT=`.
- **Workflow**: todos os jobs SDL/Android/iOS/consoles constroem o FFmpeg estático (com `actions/cache`) antes do jogo; falha do FFmpeg vira aviso, não erro.
- **Não verificado**: `video_ffmpeg.c` nunca foi compilado nem executado; os scripts de FFmpeg (principalmente consoles) e o novo `.pac` em fluxo no PSP.

## Adendo (7ª parte) - otimizações só onde precisam
- **CLUT8/recorte de texturas** (`compact`) era aplicado também no PC. Agora só liga em: PSP (sempre), `-DTCB_LOWMEM` (PS2, Dreamcast) e `-DTCB_COMPACT` (Vita, 3DS), ou
  `TCB_COMPACT=1` / `HOST_COMPACT=1` (testes). Nos PCs, Android, iOS, Switch e Wii U as texturas ficam em RGBA 8888, sem perda.
- **Resolução de render** (rasterizador SDL): era fixa em 480x272 (tela do PSP). Agora `gles_soft_set_scale()`: **2x (960x544) nos PCs**; 1x em consoles, celulares, Emscripten e LOWMEM.
  `TCB_SCALE=1..4` força em tempo de execução; `-DTCB_RENDER_SCALE=n` fixa na compilação. Medido (rasterizador por software, título): 1x ~120 fps, 2x ~45 fps - em PC lento use `TCB_SCALE=1`.
  A janela continua 960x544 e o quadro é escalado pelo SDL. Vídeo do FFmpeg (480x272) é replicado k x k.
- **iOS**: link falhava em `_ap_plat_log_flush` (símbolo fraco) -> `-Wl,-U,...` no CMake (igual ao macOS).

## Parte 8 - crash do PPSSPP (SpriteSet) e resolucao configuravel no PC
- `TCBManajer_SpriteSet` lia `var4[3]` com `var4 == NULL` (`SpriteData.pData[0]`). Causa: `SpriteData_Init__1` fazia `return false` quando uma textura
  nao carregava (PSP sem memoria), antes de ler a entrada "bin", deixando o sprite registrado sem dados. Agora a textura que falha so e registrada no log e o
  sprite carrega; `SpriteSet` tambem ignora sprites sem dados (overrides `SpriteData_Init__1`, `TCBManajer_SpriteSet`).
- PC: `--scale=N|auto`, `--max-scale=N`, `--window=WxH`, `--fullscreen`; teclas F1-F4 (1x-4x), F5 (automatico), F11. O automatico mede o tempo de trabalho por quadro e sobe/desce
  a escala. `TCB_resize()` realoca o framebuffer ao vivo. Testado 2x->1x->2x->3x no harness.
- Pendente (precisa de decisao): pre-conversao offline das texturas (recorte + CLUT8, formato carregado direto) para PSP/HTML5.

## Parte 9 - conversor offline de texturas (PTXC) + workflow de assets
- `Tools/tcb_convert_assets.py ASSETS_IN ASSETS_OUT --profile psp|lowmem|web|pc [--opaque] [--keep GLOB] [--verify]`: reescreve as entradas `png` dos `.pac`
  em **PTXC** (recorte pelo alfa + paleta de 8 bits por median-cut sobre RGBA4444 + zlib dos indices). O runtime nao decodifica PNG nem quantiza:
  `GLUtils_texImagePtxc` (gles_core.c) so descomprime e sobe a textura; `BitmapFactory_decodeByteArray` tambem entende PTXC (menus, NinePatch).
  Nos assets de teste: 506 texturas convertidas, pacs 91,0 MB -> 38,9 MB. Batalha no harness: mesmos 12115 draws / 58058 triangulos do original.
- **PC nao usa**: sobra CPU/RAM e o PNG e sem perda. `--profile pc` (ou nao converter) copia igual. psp = PSP/Vita/3DS; lowmem = PS2/Dreamcast (+ fundos
  opacos); web = HTML5. Limitacao: textura PTXC ignora a troca de paleta por PNG indexado (`Utility_loadPalette`); use `--keep 'char*.pac'` se precisar.
- Workflow: `assets_zip_url` agora alimenta o job `assets` (baixa/normaliza uma vez; artefato `TCB-assets-pc`) e `assets-convert` (matriz psp/lowmem/web ->
  `TCB-assets-psp|lowmem|web`). O `html5` empacota `TCB-assets-web`. `test_convert_assets.py` roda no job `host`.

## Parte 10 - sobreposicao de UI do Android + multiplayer TCP
- **Achado:** o `UiRoot` (Dialog/AlertDialog/ProgressDialog/Toast/setContentView) so era usado no `demo_main`; no jogo nenhuma dessas telas era desenhada nem recebia toque.
  Novo `src/ui_overlay.c`: raiz padrao (`Dialog_new(NULL)`/`AlertDialogBuilder_new(NULL)`), desenho 480x272 em tela cheia depois do quadro do jogo e roteamento de
  toque/teclas/cursor para a UI enquanto houver algo aberto (SDL/consoles em `game_boot.c`, PSP em `game_main.c`, harness em `host_game.c`).
  `ProgressDialog_setMessage` monta o painel (antes o dialogo "Please wait" nunca aparecia).
- **Multiplayer LAN (TCP direto):** `AndroidGLView_BluetoothStart` abre a "Activity" `WifiSearch` no mesmo processo (tela + dialogos LAN/Online, Server/Client, Automatic/Manual, IP);
  `killBluetooth` entrega o resultado como `onActivityResult` (iBluetoothOK/ConnectionManajer). `getLocalIpAddress` -> `ap_net_local_ip` (UDP connect; PSP: Apctl com
  conexao ao primeiro perfil Wi-Fi). "Automatic" cai no IP manual (sem `isReachable`). `NetworkClient/ServerThread`: onPre/onPostExecute agora na thread principal.
- `src/net_util.c`: `ap_net_init()` (WSAStartup, 3DS socInit, Switch socketInitializeDefault, Vita sceNet, Wii U socket_lib_init, Dreamcast net_init) — **nao compilado** fora do PC.
- SDL: teclado de texto proprio (`sdl_osk`: digitar IP/porta, Ctrl+V, Enter/Esc) — compilado, nao testado interativamente.
- Testado no PC (2 instancias, `HOST_NET_TEST`): host espera ("Waiting for Wi-Fi client..."), cliente conecta ("Wi-Fi Connected"), ambos `iBluetoothOK=1`. Batalha: 12115 draws (inalterado).
- Pendente: modo Online (OnlineLobbyClient/HttpControl), MusicPlayerActivity/StoryMode ainda nao abrem a tela (agora poderiam), HTML5 sem TCP (mostra "No local network found").

## Parte 11 - telas de View ligadas a sobreposicao (StoryMode, menus MenuKit)
- `Dialog_new/AlertDialogBuilder_new/Dialog_newTheme` recebiam `Context`/`Activity` no lugar da raiz de UI (o codigo traduzido passa `ctx`/`self`): agora so raizes criadas por
  `UiRoot_new` valem, o resto usa `UiOverlay_root()`. Cada Dialog tem `Window` proprio (flags 8 NOT_FOCUSABLE, 16 NOT_TOUCH_MODAL, 1024 FULLSCREEN): dialogo fullscreen ocupa a tela,
  NOT_TOUCH_MODAL deixa o toque passar ao jogo fora de itens clicaveis, NOT_FOCUSABLE deixa as teclas com o jogo. So AlertDialog/ProgressDialog escurecem o fundo.
- A raiz da UI acompanha o framebuffer (`Display_configure(GS_W, GS_H, density = escala)`, `UiOverlay_resize()` no `TCB_resize`): os dp da UI escalam com a resolucao do PC.
- `j2c.py`: `Externa.Aninhada.metodoEstatico(...)` (ex. `MenuKit.Overlay.create`) agora e resolvido (antes TODO).
- **Atualização (2026-12-04):** os menus estão ligados e funcionando; veja `HISTORICO.md`. O texto abaixo é o estado antigo.
- `Overlay` (MenuKit): `Overlay_create/show/dismiss` viram um Dialog fullscreen na sobreposicao. **Desligado por padrao** (`Overlay_create` devolve NULL, o menu cancela como antes;
  `TCB_MENUKIT=1` liga): MusicMenu/Picker/MenuStage dependem de Views/Drawables proprios (FxView, Slant, EqView, Chevron, ThreePartDrawable, SpotlightView) e StateListDrawable com
  `int[]` que o toolkit ainda nao cobre; com a camada ligada o heap corrompe (nao isolado). Overrides de `MenuKit_slant/plate/slantPressable/panelBackground/pressable/addFx` ja trocam esses
  Drawables/View por equivalentes nativos (nao validados).
- StoryMode: o `Dialog` do menu de sagas abre na sobreposicao (dialogs=1, visivel) com `example_StoryMode.ini`; sem as imagens/textos do mod a tela fica vazia, entao a validacao visual depende dos assets reais.
