# Tap Battle (GdGohan Mod) — Documentação do Projeto

> Documento gerado a partir do backup Sketchware `NewProject17_v1_0__com_my_newproject17__1__2026-10-18T145631.swb`.
> Serve de **pré-prompt** para pedidos futuros: cole este arquivo no início da conversa e descreva a alteração desejada.
> Tudo aqui foi lido do código-fonte do projeto. Onde algo é dedução, está marcado com **(inferido)**.

---

## 1. Visão geral

- **Jogo:** port/mod Android de um jogo de luta por toques estilo *Dragon Ball Tap Battle* (engine original da Namco Bandai: `TCBManajer`, `GameData`, `.pac`, `.dac`, "smap"). O mod é de **GdGohan** (`GdGohan/TapUtilPlus`).
- **Pacote:** `com.gdgohan.tapbattle.apk`
- **Activity principal:** `touhouflowerstap` (landscape). Outras: `AndroidData` (permissões/pasta de dados), `MusicPlayerActivity`, `ForegroundService`, Bluetooth chat (`com.lotas.bluetoothchat.*`).
- **Build:** Sketchware, `min_sdk 25`, `target_sdk 25`, `requestLegacyExternalStorage`, `hardwareAccelerated`.
- **Renderização:** OpenGL ES (`AndroidGLView`, `AndroidGLRender`, `GL20`, `Graphics2D`).
- **Lib nativa:** `libabc.so` (todas as ABIs).
- **Idiomas:** sufixos `_en`, `_pt`, `_es` nos `.pac` (`common`, `select0`, `effect`, `demo_00`, `text00`) quando existirem.

---

## 2. Estrutura do projeto (`data/files/java`)

| Arquivo / pasta | Função |
|---|---|
| `TCBManajer.java` (~35 mil linhas) | **Núcleo do jogo**: máquina de estados, combate, IA, menus, carregamento, entrada de toque, desbloqueio de chars |
| `CharT.java` | **Transformações** (`Config/CharTransformation.dac`) |
| `Swap.java` | **Troca de personagem entre P1 e P2** disparada por efeito sonoro (`Config/SwapChar.dac`) |
| `CharStore.java`, `OnlineStoreActivity.java` | Loja de personagens (local e online). Nos ports: `PortMenu.java`, `OnlineStore.java` |
| `slot.java`, `ListPicker.java` | Menu de **slot extra** (roupas/versões alternativas) |
| `Palette.java` | Menu de paletas alternativas (`AltPalette.dac`) |
| `MenuStage.java`, `MusicMenu.java`, `MenuKit.java` | Menus refatorados de cenário e música (ver `LEIAME.md`) |
| `XMLBattleAnimationEngine.java` | Animações cinematográficas em XML durante o combate |
| `Story/*` | Modo história (`StoryMode`, `StoryRepository`, `TalkingTextPlayer`, `SagaCarouselView`) |
| `Utility.java` | Leitura/escrita de todos os `.dac`/`.ini`/`.sav`, criação dos arquivos padrão (`writeExtraFiles`) |
| `GameData.java`, `PrivGameData.java` | Parser dos `.pac` (dados de sprites/animações/hitboxes) |
| `SoundEffect.java`, `Video.java`, `BackDestruction.java` | Áudio, vídeos e destruição de cenário disparados por SE |
| `extractor/*`, `builder/*`, `build/*`, `Compiler.java` | **Ferramentas internas** de extrair/reconstruir `.pac/.dac/.bin/.spr/.cnv` |
| `Controller.java`, `GamepadInput.java` | Controles virtuais e gamepad |
| `LEIAME.md`, `Wiki_TCBManajer_Technical_Wiki_EN_FULL.md` | Documentação já existente (resumida aqui) |
| `backup.zip` | Versões antigas de `MenuStage`, `Palette`, `slot`, `SoundEffect` |
| `smapold*.java.txt`, `abcdisassembly.txt`, `m.txt` | Notas/restos de testes |

`assets/` do APK: `Store/` (ícones `charNN.png`, janelas 9-patch), `Config/` (`StoryMode.ini`, `AudioSND.dac`, exemplo `xml/Example/charXX.xml`), `Extra/`, `Audios/` (incl. `Voice/*.wav` = sílabas para voz do texto falado), `font/`, `loading*.png`, `save.bin`, `mk.bin`, `update.json`.

---

## 3. Onde ficam os dados do jogo em runtime

`AndroidData.getFile(ctx, nome)` resolve a pasta de dados:

- **Android 14+/TV:** `Android/data/<pacote>/files/` (`getExternalFilesDir`)
- **Demais:** `/sdcard/Documents/TFTB/`

Na primeira execução, `Utility.writeExtraFiles()` cria (se não existirem) as pastas `Config/`, `Store/`, `Back/`, `Music/`, `frames/`, `effects/BackXX/`, `Config/Story/` e **todos os `.dac` padrão** listados na seção 6.

Arquivos `.pac` ficam na raiz dessa pasta, lidos por `Utility.readDataRaw` / `Utility.checkFile`.

---

## 4. Personagens (CHARS) — como funcionam

### 4.1 Arquivos de um personagem

Cada personagem de ID `NN` (2 dígitos) precisa de **três `.pac`** na raiz:

| Arquivo | Conteúdo | `IDList` (tipo de recurso) |
|---|---|---|
| `charNN.pac` | Dados de luta (sprites, animações, hitboxes, golpes, HDATs) | 6 |
| `chardemoNN.pac` | Demo/cinemáticas/ícones do personagem | 7 |
| `charf00NN.pac` | Dados de ficha/versão final (`charf` + `00` + NN) | 8 |

`CheckCharctorFiles()` só considera o personagem **existente** se os três arquivos estiverem presentes.

**Nomes:** `GetResName2(gw, tipo, id)` monta `strDataFolder2[tipo] + InttoString(2, id)`; para tipo 8 usa `charf` + `00` + NN. Se há slot ativo, prefixa `slotpath` e sufixa `slotprefix`; se o arquivo do slot não existe, **cai de volta** para o nome sem slot.

### 4.2 Contagem de personagens (`totalchars`)

`touhouflowerstap.totalchars = countCharFilesInAssets() + countCharFiles()`, onde `countCharFiles` conta **arquivos na pasta de dados cujo nome contém `chardemo`**.
➡ Para o jogo "enxergar" um personagem novo, basta existir `chardemoNN.pac` (e os outros dois para ser jogável). IDs devem ser **contínuos** (0..N-1): vetores como `ConfigData`, `bCharIndex`, `bCardLevelBuf` etc. são alocados com `totalchars`.

### 4.3 Slots de recursos (`LoadData` / `ChrGameData`)

Definidos em `TCBManajer`: `IDList = {0,1,4,6,6,9,7,7,7,...,8,8,13,12,6,6}`.

| Índice | Uso |
|---|---|
| 0 | `common` |
| 1–2 | `back` (cenário) |
| 3 | **char do Player 1** |
| 4 | **char do Player 2** |
| 5 | `effect` / `demo_00` |
| 6 / 7 | `chardemo` do P1 / P2 |
| 27 / 28 | **backup** do char P1 / P2 (transições/resultado/troca) |
| 29–30 | internos (resetados em `SetLoad`) |

`LoadData[3]` e `LoadData[4]` guardam o ID do personagem de cada lado; `PlayerType[0/1]` espelha. `SetLoad()` descarta/recarrega `ChrGameData[i]` quando `IDList[i] + LoadData[i]` muda.

### 4.4 Desbloqueio

Estado em `ConfigData[]` (byte[]) com layout `ConfigData[char*100 + 30 + offset]`:

| Offset | Significado |
|---|---|
| +1 | desbloqueado |
| +2 | baixado |
| +3 | versão |
| +22 | cartas equipadas |
| +53 (3 bytes) | XP/nível (`nível = valor/1000 - 1`) |
| +85 | disponível |

Lógica (`TCBManajer` ~2005–2090):
1. Em modo **Arcade (0) sem missão** e modo ≠ 8: só `bCharIndex[0]=0`, `cstatusCount=1` (apenas char00).
2. Caso contrário, chars **0–4** são liberados se os 3 `.pac` existirem.
3. Demais: `Config/CharUnlocked.sav` — linha `ALL` (ou `//ALL` comentado) libera tudo; senão desbloqueio **por nível** dos chars já liberados, ou **por Zeni** (`ZCHAR:<id>`, via `Utility.useZeni()` / `CheckCharUnlByZeni`).
4. `Utility.saveCharUnlockedState` grava o estado (formato `N:1` e `CHAR:i LEV:j UNL:k:1`).

`bCharIndex[]` / `cstatusCount` = lista exibida na seleção de personagem (ex.: tutorial: `bCharIndex[0]=0`, `cstatusCount=1`).

### 4.5 Seleção e carga

Estados `tcbNow.md` 193 e 1008–1013/1016 (seleção). Menu de ícones configurável por `Config/Icons.dac`. Depois da escolha: `LoadData[3]/[4]` → `SetLoad(gw, true)` → `GameData.Init(...)` por slot → `SoundLoad`.

### 4.5.1 Vozes e SE

`ChrSoundCount[]`/`SoundLoad` carregam os sons do personagem. Efeitos extras e BGM via `Config/Audio.dac` e `Config/AudioSND.dac` (`$SND_NN:bgm_XX=Nome`). SE de golpe = `PushSE(n)` → arquivo `se_(n-1).ogg` (ver 6.8).

---

## 5. Sistemas especiais por personagem

### 5.1 Transformações (`CharT` + `Config/CharTransformation.dac`)

Formato (uma regra por linha):

```
ACHAR:<id atual> TCHAR:<id destino> [SYNCHRO:<n>] [SYNCHROSPEED:<f>] [LIFE:<n>]
```

- **Subir** (`CharT.Back(..., isDec=false)`): usa **linhas sem `SYNCHRO:`/`LIFE:`**. Disparo: quando `Synchro[lado] >= SynchroMax[lado]` e `AngryOn[lado]` (barra de sincronia/raiva cheia, ~linha 23699). Troca o char via `SwitchCharacter(gw, lado, TCHAR, false)`, zera `Synchro`.
- **Reverter** (`isDec=true`): usa **linhas com `SYNCHRO:` e/ou `LIFE:`**; vale quando `Life[lado] <= LIFE` **e** `Synchro[lado] <= SYNCHRO` (cada condição ausente = sempre verdadeira). Verificado em ~30699/32378 (a cada tick de dano/sincronia).
- **O personagem original continua registrado:** a forma em uso é guardada à parte (`FormCache.curChar`) e apagada a cada luta, então a transformação nunca passa para a
  próxima luta nem para o modo História. Os combos seguem a forma em uso.
- `SYNCHROSPEED` (float): multiplicador do ganho de sincronia (`SYNCHRO_ADD`) enquanto aquela forma está ativa; zerado em `md == 1014`.
- Carregadas no início da luta em `transformations = CharT.InitTransformations(gw)` (~6395): cada `TCHAR` é pré-carregado em `GameData[]`. **Atenção:** na prática o `SetLoad2` recarrega o personagem inteiro com `initGameData()` (dados de golpes, hitboxes, sons e sprites do `charNN.pac` de destino); o ramo que "só troca o `imageList`" é código morto (ver seção 12).
- Exemplo padrão: `ACHAR:0 TCHAR:9 SYNCHROSPEED:0.5` / `ACHAR:9 TCHAR:0 SYNCHRO:45 SYNCHROSPEED:0.8 LIFE:80`.
- Para a forma transformada usar a **paleta do personagem anterior**: deixar a linha `CHARNN` sem definição em `AltPalette.dac`.

### 5.2 Troca P1 ↔ P2 (`Swap` + `Config/SwapChar.dac`)

```
PCHAR:<id do char P1> SE:<número do efeito sonoro>
```

Quando o SE `n` toca (`audioCheck[0]`, setado em `PushSE`) e o char do P1 é `PCHAR`, o jogo **troca os personagens dos dois lados** (com `Thread.sleep` 1500/500 ms) e `Swap.initS()` inverte `Life`, `OldLife*`, `Synchro`, `SynchroMax`. O último `GameData` de `swaps` é o char do oponente atual (`Swap.Init(gw, PlayerType[1])`).

### 5.3 Slots extras / roupas (`slot.java` + `Config/ExtraSlot.dac`)

```
ACHAR:<id> ECHAR:<prefixo>=<Nome exibido>
// ex.: ACHAR:0 ECHAR:_slot1=Goku 02
```

Pasta: `slots/CHARXX/` com `charxx_y.pac`, `chardemoxx_y.pac`, `charf0xxx_y.pac` (sufixo = `ECHAR`). Ao escolher, grava `slotprefix` e `slotpath = "slots/charNN/"`. Sem opção para o char → segue direto. Cancelar não altera nada.

### 5.4 Paletas (`Palette.dac` + `AltPalette.dac`)

- `Palette.dac`: `usePalette=true|false`, `loadPaletteOfAll=true|false`, linhas `CHARNN: pasta` / `BACKNN: pasta`.
- `AltPalette.dac`: `CHARNN:alt1=Nome` (várias por personagem). Menu `Palette.load/slot` (painel `ListPicker`).

### 5.5 Animações XML de combate (`Config/Xml.dac` + `Config/xml/*.xml`)

```
CHARNN ANO: <ano> XML:<arquivo.xml> DFXML:<arquivo_final.xml> LIFE:<n>
```

Quando o personagem P1/P2 executa a **ANO** indicada (`TCBManajer` ~34304), toca o XML. Se `Life <= LIFE`, usa o `DFXML` (versão "final"). `XMLBattleAnimationEngine.play2(...)`.
Tags da `<timeline>`: `frame` (imagem), `cpuimage`, `video`; atributos: `start`, `duration`, `x`, `y`, `moveToX/Y`, `scale`, `alpha`, `rotation`, `interpolator` (linear/easeIn/easeOut/easeInOut/bounce/overshoot), `keep`, `se`, `damage` (tira vida do char), recortes `cropX/Y/Width/Height`, e sprites direto do pac com `sprpac` + `sprimg`. `<settings pause blockTouch baseWidth baseHeight fit>` (fit: contain/stretch/cover). Exemplo em `assets/Config/xml/Example/charXX.xml`.

### 5.6 Efeitos de fundo por personagem (`ChrBgEffectAno.dac`)

`<id>=<ano>`, `Icon:<id>=<ano>`, `Render:<id>=<ano>` — substitui ANOs de efeito de fundo (`getChrBgEffectAno`) e do render (`getChrRdEffectAno`, ano 178).

### 5.7 Loja de personagens

- Local: `Store/charNN.png` (ícone), `Store/CharDescription.txt` (`Nome|Descrição` **por linha, ordem = ID**), `Store/CharValues.txt` (preço em Zeni por linha), `Store/icBg.png`, `icFg.png`, janelas `window9_*.png`.
- Online: `Store/link.txt` (URL do `.ini`) e formato `[ID]` com `name`, `description`, `price`, `thumb`, `img1..3`, `pac1..3`, `x`, `y`, `size` (ver `OnlineStoreExample.ini`).
- Cartas: `CardDescription.txt` / `CardValues.txt`. Zeni: `Utility.loadZeni/saveZeni`.

### 5.8 Modo história (`Config/StoryMode.ini`)

`UseStory=true|false`, `textpadding`, seções por dificuldade `[Easy]`/`[Normal]`/`[Hard]`, cada uma com `[charNN] dialogs=`, `fights=`, `rounds=`, `boss=`; sagas `[saga x]`/`[episode y]` (`story_start`/`story_end`); frames numerados `[1]..` com `frame` (imagem/mp4), `charframe=arquivo | left|right | x`, `dialog`, `dialogImage`, `music`, `musicloop`, `playeraudio`, `back` (cenário), `player` e `cpu` (IDs dos chars), `rounds`.

---

## 6. Arquivos `Config/` (referência rápida)

| Arquivo | Formato / função |
|---|---|
| `CharTransformation.dac` | Transformações (5.1) |
| `SwapChar.dac` | `PCHAR: x SE: n` (5.2) |
| `ExtraSlot.dac` | `ACHAR:x ECHAR:_pref=Nome` (5.3) |
| `Palette.dac` / `AltPalette.dac` | Paletas (5.4) |
| `Xml.dac` + `xml/` | Animações XML (5.5) |
| `ChrBgEffectAno.dac` | Efeitos por char (5.6) |
| `CharUnlocked.sav` | `//ALL` / `ALL` / estados de desbloqueio |
| `BackNo.dac` | `$BACK_:N=Nome` (cenários); opcional `$BACK_:3=Namek\|namek.png` |
| `BackDestruction.dac` | `NEWBACK:<n> ABACK:<n> SE:<n>` — troca de cenário quando o SE toca |
| `BackShadow.dac` / `NewShadow.dac` | `useShadow=`; `N=false` = cenário aéreo sem sombra |
| `BackScroll.sav` | `BackScroll=true` |
| `BattleBgm.dac` | `useBattleBGM=true`, `Final:n=1`, `n=1` (BGMs de luta) |
| `Audio.dac`, `AudioSND.dac` | `$SE_STOPBGM:n $TIME:t`, `$SE_MP:`; `$SND_NN:bgm_XX=Nome` |
| `Video.dac` | `SEPV:/BGPV: ... PLAYER: CPU: BACKNO: VIDEO: TIME: PAUSE: STOPBGM:` — vídeo por SE/BGM, filtrável por char/cenário |
| `CameraZoom.dac` | `useCustomZoom=`, blocos `ZoomIn`/`ZoomOut` (`a\|b\|c\|d\|e\|f`) |
| `Icons.dac` | Menu de ícones da seleção: `UseMenu`, `PersistentMenu`, `ICON: 6 ANO: n`, `ANOSEL`, `COLS`, `ROWS`, `AREAX/Y/W/H` |
| `gamepad.cfg`, `HideGamepad.ini` | Layout do gamepad virtual |
| `StoryMode.ini` | Modo história (5.8) |
| `CameraVR.ini` | Ports em C: `Camera=off/back/front`, `VR=off/phone/sbs/openxr`, `VRDepth=` |
| `news.ini` | URL do banner de notícias (nos ports, `news.png` é a cópia usada sem internet) |

> Convenção: linhas iniciadas por `//` são comentário; os parsers fazem `split` por palavra-chave e `trim`/remoção de espaços — **respeite as chaves exatas em MAIÚSCULAS**.

### 6.8 Efeitos sonoros como "gatilhos"

`TCBManajer.PushSE(n)` toca o SE e dispara em cadeia: `Swap`, `Video.Video`, `Video.VideoBGSE`, `BackDestruction.Back`. `$SE:n` → `se_(n-1).ogg`; `SE_MP:` → `se_<n>.ogg`. **Muitas mecânicas custom do mod são "ligadas" por um número de SE.**

---

## 7. Estados do jogo (`tcbNow.md`) e modos (`iPlayMode`)

Principais estados (completo na wiki original):

| `md` | Situação |
|---|---|
| 683 / 697 | Início / Título |
| 1122–1128 | Menus: Arcade / Versus / Multiplayer / Compra de cartas / Treino / Config / Música |
| 193, 1008–1016 | Seleção de personagem |
| 198, 718, 721 | Inicialização de batalha / pré-batalha / init de jogadores |
| 390 | **Combate ativo** |
| 196, 249, 809 | Pós-luta / tela principal / resultado |
| 952, 953 | Treino / IA no treino |
| 273–276, 1015 | SMAP |

`iPlayMode`: 0 Arcade, 2 Treino (vida infinita, `PracticeSetting`), 5 Ranking, 6 SMAP, 7 Dados/Cartas, 8 Versus (multi), 9 Versus local.

`LoadData` (resumo): 1–2 cenário, 3/4 chars, 5 tipo de carga, 6–13 cartas P1, 14–21 cartas P2, 27/28 backup de char. `CPULevel[2]` (IA 0–7). `PracticeSetting[0..5]`: direção, posição, tipo de IA, subcomando, reação, reservado.

Variáveis globais úteis: `Life[2]`, `OldLife[]`, `Synchro[2]`, `SynchroMax[2]`, `Angry[]`, `AngryOn[]`, `PlayerType[]`, `PlayerLife/State/XPos/YPos[]`, `iBackNo/iBackNo2` (cenário), `iDifficulty`, `iStage/iStageMax/iStagePoint`, `iZoomBase`, `_screeneffect[3..5]`, `bChrLoading` (**trava**: não mexer em char enquanto `true`), `chrDataLock` (sincronização de troca de char).

### Câmera / TCB (resumo)

`tcbNow` = tarefa ativa (`md`, `lp`, `ptr`, `_work[]`, `obj`). `tcbNow.obj`/`objExec` = objeto renderável (`x,y`, `iXZoomObj`, `wObjFlag`, `iActPrio`, `iAlpha`, `acttype`, `hit[]`). Zoom: `iZoomBase = (FocusZoom[v]-100)*_work[3]/100+100`; zoom de ação por hit 30/31 (`iActionZoom*`); zoom automático por distância (`_screeneffect`).

### `wActFlag` (flags de ANO)

1 loop · 2 fim da ano · 4 efeito de hit · 8 sem sombra (talvez) · 16 inverte X · 32 inverte Y · 64 mantém xspeed. Fora do DAC (podem funcionar): 8192 alpha/brilho, 16384 ano ligada à outra, 32768 idem por tempo.

### Acesso a dados do `.pac`

`pGameData.piGameData[piGameDataPos[hdat] + piGameDataXSize[hdat]*linha + coluna]`
HDATs conhecidos: 3 = ataque/defesa iniciais, barras de Ki e vida · 7 = níveis de carta · 37 = Angry power · 38 = carta do jogador · 39 = cenário do jogador · 40 = oponentes CPU · 136/160/162/170–250 = cartas/loja/zeni inicial. `ObjReq.acttype → ChrGameData[acttype]`.

---

## 8. Como adicionar / alterar um personagem (checklist)

1. Criar `charNN.pac`, `chardemoNN.pac`, `charf00NN.pac` com o **próximo ID livre** (sem lacunas) na pasta de dados.
2. Ícone em `Store/charNN.png`; adicionar uma linha em `Store/CharDescription.txt` (`Nome|Desc`) e em `Store/CharValues.txt` (preço) **na posição do ID**.
3. Liberar: `Config/CharUnlocked.sav` com `ALL`, ou deixar por nível/Zeni (`ZCHAR:NN`). IDs 0–4 liberam automaticamente.
4. (Opcional) paleta: `Palette.dac`/`AltPalette.dac`; roupas: `ExtraSlot.dac` + `slots/charNN/`.
5. (Opcional) transformação: linhas em `CharTransformation.dac` (subida + reversão) — o char destino também precisa dos `.pac`.
6. (Opcional) troca de lado: `SwapChar.dac`; animação XML: `Xml.dac` + `Config/xml/`.
7. (Opcional) história: `[charNN]` e frames em `StoryMode.ini`; ícone no menu: `Icons.dac`.
8. Personagem de MUGEN: o conversor faz os passos 1 e 2 sozinho. Veja `MUGEN.md`.

---

## 9. Armadilhas conhecidas

- `SetLoad2` só aceita slots 3, 4, 27, 28 e **exige** `transformations`/`swaps` não nulos; ele recarrega o personagem inteiro (golpes, hitboxes, sprites) — ver seção 12.
- Vários trechos usam **laços de espera ocupada** (`while (!z) {}`, `while (bChrLoading) {}`) — risco de travar/consumir CPU (`CharT.Back`, `Swap.CpuPlayer`). O `LEIAME.md` sugere `MenuKit.Gate`/`X.await()`.
- Parsers de `.dac` usam `Integer.parseInt` sem proteção em alguns pontos → linha malformada pode derrubar/ignorar a regra.
- `checkT()` em `CharT` testa `SYNCHRO:` antes de `SYNCHROSPEED:`/`LIFE:`; ordem dos campos na linha importa (`TCHAR` → `SYNCHRO` → `SYNCHROSPEED` → `LIFE`).
- Arquivo `.dac` ausente em menus antigos deixava `mshow3 = true` e travava o jogo (corrigido nos menus refatorados).
- `TCBManajer` ~6477: `Palette.load(ctx,"Back",{1,2}, MenuStage.iBackNoS)` usa `iBackNoS` (vale -1 fora do menu de cenário) — provavelmente deveria ser `iBackNo`.
- `MusicPlayerActivity.onStop()` recarrega `bgm_00.ogg` quando parado (sobra de teste).
- Android 11+: acesso à pasta depende de `AndroidData` (`Android14` → `getExternalFilesDir`).

---

## 10. Como pedir alterações (guia para futuros prompts)

Ao pedir algo, informe:

1. **Arquivo(s)** envolvido(s) (`TCBManajer`, `CharT`, `Swap`, `slot`, `Utility`…) e, se possível, **linha/função** (`SetLoad2`, `SYNCHRO_ADD`, `CheckCharctorFiles`…).
2. **Personagem(ns)** pelo **ID numérico** (e o ANO/SE/HDAT, se aplicável).
3. Se a mudança é de **código** (Java) ou de **dados** (`.dac`/`.ini`/`.xml`) — muita coisa é configurável sem recompilar.
4. Entregar **patch/arquivo completo** compatível com Sketchware (pacote `com.gdgohan.tapbattle.apk`, sem `R` novo, Java 7/8, `min_sdk 25`).
5. Preservar: assinaturas públicas usadas por `TCBManajer` (`slot.slot`, `Palette.load`, `MenuStage.iBackNoS`, `CharT.Back/initT`, `Swap.CpuPlayer/initS`).

**Limitações desta documentação:** `TCBManajer.java` tem ~35 mil linhas e foi lido por busca dirigida (carregamento, desbloqueio, transformação, troca, XML, loja); a lógica interna de golpes/IA/HDATs vem principalmente da wiki já existente no projeto. Os `.pac` reais dos personagens **não estão no backup** (só código, assets e ícones de loja).

---

## 11. Diagnóstico de LAG (causas confirmadas no código)

**Modelo de threads:** a lógica do jogo roda **dentro do `onDrawFrame` (thread GL)**: `AndroidGLRender.onDrawFrame → TCBManajer.Run(gw)`. Tudo que bloqueia essa thread vira queda de FPS. Além disso `onDrawFrame` **pula o frame** enquanto `TCBManajer.bChrLoading == true` e engole qualquer exceção (`catch (Exception ignored) {}`), o que esconde erros.

Ordem de gravidade (da pior para a menos pior):

### 11.1 `CharT.Back()` — o maior vilão
Chamado a cada `LIFE_DEC` (todo dano, ~14 chamadores), a cada `SYNCHRO_DEC` (7 chamadores, gasto de sincronia/golpes especiais) e no gatilho de sincronia cheia (~23699). **A cada chamada:**
1. `Executors.newSingleThreadExecutor()` novo, **nunca encerrado** (`shutdown()` ausente) + `Handler` na main thread;
2. `logAllIntValues()` usa **reflexão em TODOS os campos** de `TCBManajer` (cada `int`, `int[]`, `int[][]`, `byte[]` — inclui `ConfigData` de ~13 KB), monta uma String enorme e **grava `log.txt` em disco** (`saveLogToFile`, sobrescrevendo);
3. Abre e lê `Config/CharTransformation.dac` linha a linha;
4. A thread do jogo fica em **espera ocupada** `while (!z) {}` (100% de CPU) até a main thread terminar tudo isso. `z` é `volatile`, mas não há timeout: se a main thread estiver ocupada (UI, Toast, `Thread.sleep` do `Swap`), o jogo congela.
➡ **Correção recomendada:** remover `logAllIntValues` (ou deixá-lo só sob `Utility.DebugMode2()`); ler `CharTransformation.dac` **uma vez** para uma lista em memória (`List<Rule>`); executar a verificação **síncrona na própria thread do jogo**, sem executor, sem handler e sem `while(!z)`; só chamar a regra quando `Synchro`/`Life` realmente cruzarem o limiar.

### 11.2 Padrão "executor + Handler + arquivo na main thread" por efeito sonoro
`PushSE(n)` (~838) chama, **a cada SE**: `Video.Video()`, `Video.VideoBGSE()` e `BackDestruction.Back()`. Cada um cria `newSingleThreadExecutor()` (sem `shutdown`), faz um "pulo" inútil para a main thread (`handler.post`) e **lê o `.dac` correspondente na UI thread** (`Video.dac` 2× por SE, `BackDestruction.dac`). `Swap.CpuPlayer` repete o padrão. Além disso `SoundEffect.playSEPlus` / `readAudioDacAndPlay` reabrem `Audio.dac` a cada SE (e podem **regravá-lo** se a 1ª linha não for `Extra audio function made by GdGohan`).
➡ **Correção:** carregar `Video.dac`, `BackDestruction.dac`, `Audio.dac`, `SwapChar.dac` **uma vez** (cache por `lastModified`) em mapas `SE → ação`; sem threads novas por evento.

### 11.3 Leituras de arquivo sem cache em caminhos quentes
- `_SetAct()` (`TCBManajer` ~34280): para P1/P2 (`var2 == 3/4`) chama `Utility.getFinalAnim()` e depois `Utility.getAnim()` — **2 leituras de `Xml.dac` a cada troca de animação** (ataque, movimento…).
- Também sem cache: `isAirBack` (`BackShadow.dac`, ~24839), `loadPalette/checkAltPalette`, `getGdtBGM/getFinalGdtBGM`, `loadCharUnlockedState` (7 usos), `getIcon*`, `FontValues`, `storyTextPadding`.
- **Já têm cache (não são problema):** `setZoomIn/setZoomOut` (campos estáticos `ZoomIn/ZoomOut`), `getChr*EffectAno`, `useShadow`, `useStory`, `loadPalette()` booleano, flags `useXxx`/`DebugMode2`.
➡ **Correção:** um `ConfigCache` único (Map<String, parsed>) carregado em `writeExtraFiles()`/ao abrir a luta e invalidado só por `lastModified`.

### 11.4 Esperas ocupadas na thread do jogo (22 laços)
`while (bChrLoading) {}` (20× em `TCBManajer`), `while (bDrawImage) {}` (`SetLoad2`), `while(!z){}` (`CharT`, `Swap`). Todos giram a 100% de CPU; `bChrLoading` fica `true` durante todo o carregamento do personagem (inclusive o da transformação), então **o desenho também pula frames** nesse período. Sugestão: trocar por `Object.wait/notify` ou `CountDownLatch` (o `MenuKit.Gate` do projeto já resolve o mesmo para menus).

### 11.5 Carga pesada no meio da luta
Ver seção 12 (recarregar `.pac` + texturas no instante da transformação, na thread GL).

### 11.6 Outros pontos
- `Swap.CpuPlayer` faz `Thread.sleep(1500)` e `Thread.sleep(500)` **dentro de `handler.post` (main thread)** ⇒ UI congelada ~2 s, e chama `SwitchCharacter` (que cria texturas GL via `GameData.Init`) **fora da thread GL** (usa `gw.gl`, que é zerado ao fim de cada frame) ⇒ risco de textura preta/crash **(inferido)**.
- `Utility.showToast` em caminhos de depuração (`DebugMode2`) a cada transformação.
- `AndroidGLRender` itera `Utility.GIFtex` e `GameData.temp/temp2.models` todo frame.
- `catch (Exception ignored)` no `onDrawFrame` e `catch (Exception e) {}` vazio no case 902 ocultam falhas; ao depurar lag/crash, logar essas exceções.

**Como medir (sugestão para prompts):** envolver `CharT.Back`, `_SetAct`, `PushSE` e `SetLoad2` com `System.nanoTime()` e logar quando passar de ~2 ms por frame (orçamento a 60 FPS ≈ 16 ms).

---

## 12. Transformação — fluxo completo e "gambiarras" atuais

### 12.1 Fluxo (subida)
```
Estado 901/902 (carregar sincronia, tecla 16640)  →  SYNCHRO_ADD até Synchro >= SynchroMax
  → PushSE(7), synchronized(chrDataLock)
  → if AngryOn[lado]: CharT.Back(LoadData[lado+3], lado+3, false)
       (lê CharTransformation.dac; usa linhas SEM SYNCHRO:/LIFE:; ACHAR == char atual)
     → iPlayerNoT = TCHAR; synchrospeed = SYNCHROSPEED; check = true
  → CharT.initT(lado+3) → TCBManajer.SwitchCharacter(gw, lado+3, TCHAR, false)
       → SetLoad2(gw, slot+24, TCHAR, false)
  → AngryOn=false, Angry=0, Synchro=0 (ou 100/Angry=100/AngryOn=true se PracticeSetting[1]!=0)
  → _SetAct(..., 256) → md 903/904 → volta ao 864
```
### 12.2 Fluxo (reversão)
`LIFE_DEC` e `SYNCHRO_DEC` terminam chamando `CharT.Back(LoadData[lado+3], lado+3, true)`; se alguma linha **com** `SYNCHRO:`/`LIFE:` casa (`Life <= LIFE` e `Synchro <= SYNCHRO`), faz `initT` voltando ao `TCHAR` da regra.

### 12.3 O que `SetLoad2` realmente faz (`TCBManajer` ~32571)
1. `bChrLoading = true`; espera `bDrawImage` (laço vazio); aceita só slots 3/4/27/28.
2. Escreve **o novo ID em `LoadData[slot+24]` (27/28) E em `LoadData[slot]` (3/4)** + `PlayerType` + `CreatedAct/Create` ⇒ **o "backup" 27/28 deixa de guardar o personagem original**; a volta só funciona por regra de reversão no `.dac`.
3. `ChrGameData[i] = initGameData(...)` ⇒ `GameData.Init2` faz `Dispose()`, lê `charNN.pac` do disco, decodifica e **cria texturas** (na thread que chamou). **O `ChrGameData[i]` antigo não recebe `Dispose()`** ⇒ texturas GL e memória do personagem anterior vazam até o contexto ser recriado (`SetLoad` normal faz `Dispose`; `SetLoad2` não).
4. O trecho "se `imageList == null`, copiar de `transformations[]`" é **código morto**: `GameData.imageList` é inicializado com `new ArrayList<>()` e nunca vira `null`. Logo o pré-carregamento de `transformations[]`/`swaps[]` no início da luta (`InitTransformations`, ~6395) **só consome tempo e VRAM** sem ser usado.
5. Zera `obj.pat/time/wActFlag`, `disableEffects = true`, `SoundLoad()`.

> ⚠️ **Correção a uma afirmação anterior:** a transformação **substitui os dados completos** do personagem (golpes, hitboxes, sons), não apenas o `imageList`.

### 12.4 Bugs/fragilidades concretas
- **`InitTransformations` e `Swap.Init` mapeiam por número de linha**: contam linhas que começam com `ACHAR:`/`PCHAR:` (`getMaxTChar`), mas depois leem "a linha de índice i" do arquivo inteiro. **Qualquer linha em branco, comentário (`//`) ou cabeçalho** desalinha o índice → `TCHAR` errado ou `NumberFormatException` (capturado → `transformations = null` → `SetLoad2` retorna `false` e **nenhuma transformação acontece**). Cada índice também reabre o arquivo (O(N²) de leituras).
- **Parse frágil:** `checkT()` testa `SYNCHRO:` antes de `LIFE:`; a ordem esperada é `ACHAR → TCHAR → SYNCHRO → SYNCHROSPEED → LIFE`. `Integer.parseInt`/`Float.parseFloat` sem proteção dentro de `Back` (exceção engolida, `z = true` ainda é setado).
- **Condição da reversão:** com linha só `LIFE:` ou só `SYNCHRO:` o outro critério é "sempre verdadeiro" ⇒ pode reverter imediatamente após subir (ex.: `Synchro` zerado logo após transformar satisfaz `Synchro <= 45`; o exemplo padrão depende de `LIFE:80`).
- **`check`/`iPlayerNoT`/`synchrospeed` são estáticos globais**, compartilhados por P1 e P2; chamadas quase simultâneas (dano nos dois lados) podem trocar o `TCHAR` do lado errado.
- **`synchrospeed`** só é zerado em `md == 1014` (~5284) — vaza para a luta seguinte se não passar por esse estado.
- **Paleta:** a forma nova herda paleta só se `AltPalette.dac` não definir `CHARNN` (ver 5.1).
- **Sem Dispose / sem cache / sem thread segura** (seções 11.1 e 12.3).

### 12.5 Refatoração sugerida (sem mudar o formato do `.dac`)
1. `TransformTable` estática: parse **uma vez** de `CharTransformation.dac` → `List<Rule{achar,tchar,synchro,synchroSpeed,life,isRevert}>` (ignorando `//` e linhas vazias), recarregada só se `lastModified` mudar.
2. `CharT.Back(...)` vira consulta em memória na **thread do jogo**, sem executor, sem Handler, sem `while(!z)`, sem `logAllIntValues`.
3. `SetLoad2`: chamar `ChrGameData[i].Dispose(gw)` antes de substituir; **remover o pré-carregamento** `transformations[]/swaps[]` (ou usá-lo de fato como cache de `GameData` por ID, com LRU e `Dispose` ao sair da luta).
4. Guardar o personagem **original** em `LoadData[27/28]` (não sobrescrever) para reversão confiável e para restaurar ao fim da luta.
5. Estado de transformação **por lado** (`int[2]`), não estático único.
6. Mover `Swap.CpuPlayer` para a thread do jogo, trocando `Thread.sleep` por contador de frames.

### 12.6 Funções/linhas-chave para prompts de correção
| Assunto | Onde |
|---|---|
| Regra e leitura do `.dac` | `CharT.Back`, `CharT.checkT`, `CharT.getMaxTChar`, `CharT.InitTransformations` |
| Gatilho de subida | `TCBManajer` ~23684–23710 (case 902) |
| Gatilho de reversão | `LIFE_DEC` (~30676), `SYNCHRO_DEC` (~32372) |
| Troca efetiva | `SwitchCharacter` (~32780) → `SetLoad2` (~32571) → `initGameData` |
| Pré-carga (dispensável) | `TCBManajer` ~6395 (`transformations`, `swaps`) |
| Sincronia | `SYNCHRO_ADD` (~32357), `ANGRY_ADD`, `SynchroMax = GetSynchro()` (~6569) |
| Troca P1↔P2 | `Swap.CpuPlayer/initS/Init`, `LIFE_DEC` (~30692) |
| Loop do jogo | `AndroidGLRender.onDrawFrame` (~103) |



## Carregador de mods

Um mod é uma pasta em `Mods/<nome>/`. Na **raiz do mod** ficam os arquivos de identificação (`mod.ini`, `mod_icon.png`) e em **`assets/`** ficam os dados, com o **mesmo formato da pasta de dados do jogo** (`Config/`, `Dump/`, `*.pac`, `Back/`, `Music/`, `Store/`...), como o TFTB. Sem a subpasta `assets/`, a própria pasta do mod vale como dados (formato antigo).
Nos ports em C a pasta de dados do jogo é a própria `assets/`, então o mod fica em `assets/Mods/<nome>/assets/`.
Os dados essenciais (`gamedata.pac`, `text00.pac`, `mk.bin`, `save.bin`) também podem vir da pasta `assets/` do mod; o que faltar vem do jogo base. O jogo base ainda precisa ter `gamedata.pac` para iniciar.
**Mod de conteúdo base/exemplo:** a pasta `base/` do repositório (`base/mod.ini`, `base/mod_icon.png`, `base/LEIA-ME.txt` e `base/assets/` com os arquivos de referência). Copie-a para `Mods/base/` e use de modelo. A fonte do mod é o `font.ttf` (ou `.ttc`/`.otf`) na raiz do mod, ao lado de `assets/` (ou dentro de `assets/`); só os ports em C usam, o APK Java não precisa. Sem ela vale a fonte do jogo.

- **Sem a pasta `Mods/` nada muda.** Com pelo menos um mod, a tela "Escolha o mod" aparece antes do jogo carregar, com o fundo do PSP (`Config/ModLoader/bg.jpg`). A escolha fica salva em `Config/ModLoader.sav`.
- **Arquivos opcionais na raiz do mod (ou em `assets/`):**
  - `mod.ini` com `Name=`, `Author=`, `Description=` e `Icon=` (caminho do ícone dentro do mod);
  - `mod_icon.png`, ou `MODICON.PNG`, ou `Config/PSP/MODICON.PNG`. Sem ícone vale `Config/ModLoader/mod_icon.png`.
- **O que vem de onde:** um arquivo que o mod não tem vem do jogo base, **menos `Config/`**: o mod tem as próprias opções e saves (Zeni, personagens liberados...), criados do zero se faltarem. Listas de pastas (os `.pac` de personagens) leem só a pasta do mod.
- **Ainda não existe:** mod em `.zip` e o carregador no JavaME (o JAR não troca de dados em tempo de execução).
- Código: `java/ModLoader.java` (tela e redirecionamento em `AndroidData.getFile`), `src/mod_boot.c` (boot dos ports em C). No Android a tela abre no `AndroidData`, antes da Activity do jogo.

## Luta em rede: dados iguais nos dois aparelhos

Ao conectar (Bluetooth ou Wi-Fi), `java/NetSync.java` faz um handshake `TCB2`. Ele **não conversa com versões anteriores** (`TCB1`): os dois aparelhos precisam ter esta versão.

- **Personagens e cartas:** cada lado manda uma impressão digital de cada `.pac`, calculada só sobre os blocos de lógica (`bin`, `cnv`, `dac`, `act`): **texturas, sprites e sons não contam**. Assim um mod pode ter a versão high e a low memory (texturas reduzidas) e os dois se entendem. Só valem os personagens idênticos na lógica. Ter a mesma quantidade de personagens não basta.
- **Referência:** é o aparelho com **menos memória** (`Runtime.maxMemory`; nos consoles, a RAM livre do jogo). Empate: quem criou a sala.
- **Opções de simulação:** `Config/BackDestruction.dac`, `StageLimit.dac`, `CharTransformation.dac` e `SwapChar.dac`. O aparelho que não é a referência passa a ler a cópia da referência enquanto durar a conexão (pasta `cache/netsync/`) e volta aos próprios arquivos ao desconectar. Arquivos maiores que 16 KB não são enviados.
- Limite: o que o jogo lê só uma vez no boot (e não por luta) continua vindo do arquivo de cada aparelho.
