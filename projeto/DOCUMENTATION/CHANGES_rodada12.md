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
