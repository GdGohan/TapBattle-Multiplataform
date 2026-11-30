# AUDITORIA — FASE 1 (AndroidToPSP)

Fonte analisada: `java__1_.zip` (142 arquivos `.java`, 91.431 linhas, pacote `com.gdgohan.tapbattle.apk`) e
`android_psp_compat.zip` (camada C já existente, 53 arquivos). Dados brutos: `data/INVENTORY.csv`, `data/audit.json`
(gerados por `Tools/audit_java.py`, reexecutável). Nada aqui foi compilado para PSP (ver CHECKPOINT.md).

## 1. Inventário (por grupo funcional)
| Grupo | Arquivos | Linhas | Observação |
|---|---|---|---|
| Núcleo do jogo (TCBManajer, TCBMan_2, GameData, PrivGameData, GlobalWork, ObjReq, a, slot, Swap, ComboEngine, Effects, TeamMode...) | 22 | 45.788 | `TCBManajer.java` sozinho tem 1,37 MB (~36 mil linhas), código **descompilado** (variáveis `var1..varN`, `label613`) |
| Gráficos (Graphics2D, GL20, AndroidGL*, StringTexture, offscreen, ImageDecoder, Palette, XMLBattleAnimationEngine...) | 17 | 7.407 | |
| Menus/UI Android (NewMenu, MenuKit, MenuStage, ListPicker, Story/*, ExtraModes, CharT, FormCache...) | 22 | 10.115 | dependem de View/Dialog/ListView |
| Armazenamento/SO (Utility, AndroidData, FileAccessHelper, Downloader, ForegroundService, touhouflowerstap, DumpMigrator...) | 12 | 4.206 | |
| Rede/Bluetooth/Online (+ módulo `com/lotas/bluetoothchat`) | 15 | 5.103 | fora do escopo no PSP (ver plano) |
| Vídeo (Video, VideoTexture, WebmAlpha, AlphaDecoder, VideoLog) | 5 | 2.726 | MediaCodec/VideoView |
| Áudio (SoundEffect, MusicMenu, MusicPlayerActivity) | 3 | 1.902 | |
| Entrada (Controller, KeyData, GamepadInput) | 3 | 1.346 | |
| Ferramentas offline (builder/, extractor/, legacy/, ExtractBinChar/, Extras/, build/, util/, Compiler) | 34 | ~12 mil | geram/extraem .pac/.dac/.spr/.bin; **não rodam no jogo no PSP** |

**Atualização (libs.jar recebido):** `GlobalH` e `ext.o` estão no `libs.jar` (`ext.a` não é classe: é o campo `ext.o.a`). Decodifiquei o `<clinit>`
(`Tools/classdump.py`): `GlobalH.isPriv=false`, `GlobalH.DECO_DATA_SIZE=0`, `ext.o.a=false`, todos os `*_TYPE`/`codec_*`/`ext.o.b..r` = 0 e `dataFolder`
= 17 nomes (common, select0, back, back, bobj, bobj, char, chardemo, charf, effect, demo_00, demo_08, font00, card_preview, gamedata, text00, card).
Consequência: no build recebido `dataSize=0`, `privData` não é criado e os ramos `o.a || isPriv` (ex.: `SoundEffect` 22050 Hz/4410) ficam **desativados** —
`PrivGameData` (buffer de 7 MB) é código morto candidato a exclusão. As demais classes do jar (okhttp3, gson, okio, nanohttpd, StickySwitch, multidex,
billing, Smap.Market, SketchApplication/DebugActivity) **não são usadas** pelo código do jogo, exceto `NanoHTTPD` (import em `touhouflowerstap`/`smap`/Bluetooth)
e `androidx.documentfile.DocumentFile` (SAF em `AndroidData`); nada disso é necessário no PSP.

## 2. Mapa de dependências
Matriz completa em `data/audit.json` (`deps`: classe → classes do projeto que ela referencia). Nós mais referenciados (fan-in):
`Utility` (27), `GlobalWork` (11), `a` (9), `Config` (9), `TCBManajer` (8), `AndroidData` (8), `GameData` (6), `AndroidGLTexture` (6).
`Utility` (93 KB) é o ponto central de I/O, arquivos, gamepad e SO — será o primeiro módulo a reescrever.

Android mais usado (nº de arquivos que importam): Context 44, Activity 33, Bitmap 30, View 28, Log 25, Handler 24, TextView 22,
Looper 22, Build 22, BitmapFactory 22, Toast 19, LinearLayout 18, Bundle 18, Environment 17, MediaPlayer 17, Intent 17,
Canvas 14, AlertDialog 14, GL10 13, ListView 13, MotionEvent 12, Paint 12, VideoView 8, GLES20 8.
Java padrão mais usado: ArrayList 53, File 46, List 42, IOException 35, InputStream 30, HashMap 28, BufferedReader 28,
Arrays 21, FileOutputStream/FileInputStream 19, Executors 12, regex (Pattern/Matcher) 11, ByteBuffer 11, reflection (`Field`) 7.
(Os números do prompt são indicadores; estes foram medidos nos arquivos recebidos.)

**Cobertura do Android pela camada `android_psp_compat`** (heurística: a classe importada aparece por nome nos `.h/.c` da camada; `data/android_coverage.csv`):
101 de 172 classes distintas e **756 de 939 ocorrências de import (≈81%)**. Sem símbolo (maioria ciclo de vida/rede, não necessários): Bundle 18, Intent 17,
DialogInterface 13, WindowManager 11, AdapterView 9, Window 6, Bluetooth*, SurfaceView/Holder, GLSurfaceView, Service/Notification*, WebView, Movie,
MediaCodecList/Image, DocumentsContract. Atenção: isto mede **presença de nome, não completude de métodos**; a conferência por método é tarefa da Fase 4.

## 3. Classe principal
`touhouflowerstap extends Activity` (13 KB). `onCreate` (linha 240): cria `GlobalWork`, `Graphics2D.Init()`, `AndroidGLView`,
`Utility.writeExtraFiles()`, `loadZeni()`, `loadGamepadConfig()`, aloca `TCBManajer.ConfigData` (≈143,4 bytes × nº de personagens, mín. 90).
Idioma: `Locale` → lng 0..3 (outro/en/pt/es). Entrada de teclado/gamepad via `Utility.gamepad`.

## 4. Ciclo de execução
`AndroidGLView` (GLSurfaceView) → `AndroidGLRender.onDrawFrame()` a cada quadro:
(1) atualiza texturas animadas GIF/APNG/vídeo; (2) desenha modelos 3D de `GameData.temp/temp2`; (3) chama
`TCBManajer.Run(GlobalWork)` (linha 31911) ou `TCBMan_2.Run` — a **máquina de estados do jogo**, que lê o controle
(`controller.SetKey`, `Utility.injectGamepad`, `applyGamepadButtons`), atualiza e desenha (`Draw`, `DrawExec`, `DrawText`).
Há pausa por `bAppPause/iPauseWait`, `bThreadActive` (encerra), `XMLBattleAnimationEngine.pausegm`, `bStory`. No PSP isto vira um `while(running)` único.

## 5. Sistema gráfico
`Graphics2D` (sprites/quads com shader trivial GLES20 — MVP × posição; textura × cor), `GL20` (emulação GL10 sobre GLES20),
`AndroidGLTexture` (PNG/JPG/GIF/APNG/vídeo/indexado), `StringTexture`/`BitmapTextRenderer` (texto), `AndroidGLModel` (modelos 3D com
`GL_LIGHTING`/`GL_LIGHT0`), `offscreen` (render-to-texture), `ShadowBlob`. A camada C existente emula só os shaders conhecidos;
**iluminação não é emulada** e há limite de textura 512×512 e potência de 2 no PSP. Resolução lógica **não é fixa**: vem do
tamanho da surface (`iScreenBaseWidth/Height`, `fScreenGameScale`) — a escala para 480×272 deve ser definida na Fase 2.

## 6. Sistema de áudio
`SoundEffect` (46 KB; singleton, `MediaPlayer` para BGM/SE, `SoundPool`, `AudioTrack`), `MusicMenu`. Os arquivos de som são `.ogg`
(88 referências), `.wav` (8), `.mp3` (2). Volumes BGM/SE ficam em `TCBManajer.iSoundVolume[0..1]`, gravados em
`ConfigData[2]` e `ConfigData[3]` (escala 0–208). **Portanto as configurações de áudio vivem dentro do `save.bin`**, não em
arquivo próprio (ver ponto de atenção abaixo).

## 7. Sistema de entrada
`Controller` (45 KB; `SetKey(KeyData)`, `GetTapX/Y`, `ButtonObject[10]`, `GamePad`) trata **toque**: botões desenhados na tela, multi-touch
até 10 dedos (`KeyData`). `GamepadInput` + `Utility.injectGamepad` convertem gamepad em botões/direcionais; `Config/gamepad.cfg`
define posições do analógico virtual (LEFT_STICK/…, CENTER_X/Y, RADIUS). Não localizei ainda a opção de menu que "ativa modo de toque"
(requisito 18); fica como tarefa da Fase 2 (buscar em `TCBManajer`/`Utility`).

## 8. Recursos externos
Extensões citadas em strings do código (nº de ocorrências): `.ogg` 88, `.pac` 86, `.png` 83, `.dac` 81, `.txt` 79, `.bin` 28, `.ini` 27,
`.spr` 13, `.act` 10, `.mp4` 9, `.wav` 8, `.gif` 6, `.cnv` 6, `.jpg` 4, `.xml` 2, `.mp3` 2, `.db` 2, `.data` 2, `.webm` 1, `.json` 1, `.gdt` 1.
Formatos proprietários do jogo: **.pac** (contêiner, 86), **.dac/.mpt/.ano** (animação), **.spr**, **.cnv**, **.act**, **.gdt**.
Leitura/escrita centralizada em `Utility.readDataFile/writeDataFile`; `save.bin` é copiado dos assets se não existir (`Utility.java:2224`).
Rede: ver `NETWORK.md` (Wi‑Fi local por TCP é portável; Bluetooth, `HttpControl`, `Downloader` e loja online não).

### ⚠ Pontos de atenção (requisitos 18 e 20)
> **Atualização v007:** a dúvida sobre `tmptmptmp.data` está **resolvida** (D-003 / SMAP_BANDAI.md): é cache temporário do fluxo SMAP ligado a `mk.bin`, sem Savedata próprio e sem relação com áudio. Portanto **não é necessário dividir `ConfigData`**; as configurações de áudio continuam dentro de `save.bin`. Os parágrafos abaixo são histórico.

* **CORREÇÃO (v004, substitui a da v003 sobre código morto): ver SMAP_BANDAI.md. `HttpControl` É chamado (pelas classes jp.co.bandainamcogames do jar) e `tmptmptmp.data` é usado.**
* (texto da v003, ainda válido no que descreve o arquivo) **`tmptmptmp.data` existe no Java**, mas só em `jp/co/bandainamcogames/Smap/Util/HttpControl.java` (linhas 62 e 68,
  `connectGetBinary`): é o **buffer temporário** onde uma resposta HTTP GET é gravada em `getFilesDir()` e relida. No ZIP de fontes nenhuma classe chama
  `HttpControl`, mas as classes do `libs_1.jar` (SmapaCommon, SignatureActivity) chamam: **não é código morto**. Na v001/v002 eu escrevi que o nome não aparecia: foi erro meu (a saída da busca estava
  cortada e li errado). Ou seja, **no código recebido ele não guarda configurações de áudio** — estas ficam em `save.bin` (`ConfigData[2..3]`).
  Preciso que você confirme se, no seu fluxo/mod, `tmptmptmp.data` é usado como arquivo de áudio por algum outro código que não está no ZIP.
* O prompt diz que `tmptmptmp.data` guarda configurações de áudio, mas no código os volumes estão em `save.bin` (`ConfigData[2..3]`).
  Se os dois forem separados no PSP, é preciso **dividir** `ConfigData` (progresso vs. áudio) — decisão registrada em DECISIONS.md (pendente).

## 9. Estimativa de complexidade
* Total: ~91 mil linhas Java; **portáveis ao PSP (jogo em si)** ≈ 60–65 mil (núcleo 45,8 mil + gráficos + entrada + áudio + armazenamento);
  o resto é rede, ferramentas offline e UI Android a reescrever.
* **Risco alto**: `TCBManajer` (36 mil linhas descompiladas, labels/`var` numéricos, estado estático global) — converter à mão é inviável;
  exige tradutor Java→C semiautomático (subconjunto de Java usado) ou reescrita guiada por módulos do `Run()`.
* **Risco alto**: memória (PSP: 32 MB úteis; `ConfigData`, bitmaps, buffers de 7 MB; Java usa GC/`ArrayList`/`HashMap`/regex/reflection).
* **Risco médio (era alto)**: vídeo (MediaCodec, MP4/WebM com alfa). O pipeline de conversão já existe e foi verificado em estrutura (§11); falta validar a leitura pelo `sceMpeg` no PPSSPP (E3) e decidir o enquadramento (crop/bbox, §11).
* **Médio**: menus (≈10 mil linhas sobre View/ListView), 3D com iluminação, texto/fontes, formatos proprietários (.pac/.dac).
* **Baixo/médio**: entrada, áudio (mixer já existe na camada C), armazenamento.
Ordem de grandeza: projeto de **meses**; esta auditoria não permite prometer prazo.

## 10. Plano de conversão
Classificação (1 Essencial · 2 Secundária · 3 Interface Android · 4 Gráfico · 5 Áudio · 6 Entrada · 7 Armazenamento · 8 Comunicação · 9 Utilitário)
| Classes | Classe | Estratégia |
|---|---|---|
| TCBManajer, TCBMan_2 (alt.), TCB, GameData, PrivGameData, GlobalWork, ObjReq, slot, a, Swap, StageLimit, PreBattle, TeamMode, ComboEngine, Effects, Config, GameTimer | 1 Essencial | Reescrita/tradução por módulo, a partir do `Run()` |
| Graphics2D, GL20, AndroidGL*, StringTexture, offscreen, BitmapTextRenderer, ImageDecoder, Palette, ShadowBlob, XMLBattleAnimationEngine | 4 Gráfico | Backend sceGu próprio sobre `gles_*` existente; 3D com luz por vértice |
| SoundEffect, MusicMenu | 5 Áudio | Mixer existente (`media.c`); converter .ogg→formato PSP via Tools |
| Controller, KeyData, GamepadInput | 6 Entrada | Reescrever: sceCtrl → `KeyData`/botões; **sem** modo de toque |
| Utility, AndroidData, FileAccessHelper, touhouflowerstap | 7/9 | Camada de armazenamento `ms0:/` + Savedata Utility |
| NewMenu, MenuKit, MenuStage, ListPicker, LoadingOverlay, Story/*, ExtraModes, CharStore, CharT, FormCache, TournamentBracketView, OnlineStoreActivity | 3 Interface Android | Reescrever sobre o toolkit `android_ui.h`; OnlineStore e DebugMenu provavelmente cortados |
| Video, VideoTexture, WebmAlpha, AlphaDecoder | 4/5 | Rota 1 (overlay) e rota 2 (textura), D-014. Conversão pronta em `Tools/pmftools` (§11); backend PSP pendente de E3 |
| Bluetooth*, Wifi*, Online*, smap, HttpControl, Downloader, com/lotas/* | 8 Comunicação | Excluir da primeira versão (ad-hoc Wi‑Fi só se pedido) |
| builder/, extractor/, legacy/, ExtractBinChar/, Extras/, build/, util/, Compiler, DumpMigrator, ResourceMiner | 9 Utilitário | Ferramentas offline: não portar; usar os **conversores Python** |

Sequência proposta (ajusta a do prompt, por dependências):
1. Decidir `tmptmptmp.data` (GlobalH/ext.o já resolvidos pelo libs.jar). 2. Fase 2: definir resolução lógica, escopo de vídeo/rede, formato de tradução do `TCBManajer`.
3. Conversores Python (media/audio/resource); vídeo já tem pipeline (§11), falta E3. 4. Projeto PSPSDK compilável (validar a camada existente com `psp-gcc` — **ainda nunca feito**).
5. Entrada + carregador de recursos + mods. 6. Savedata. 7. Tradução do núcleo em fatias do `Run()`. 8. Integração, emulador (PPSSPP), otimização.

## 11. Etapa de vídeo: estado atual (v010)

**Pipeline (em `Tools/pmftools/`):** `pmf_toolkit.bat` (menu: `1` vídeo → PMF, `2` PMF → MP4, `F` alterna enquadramento crop/letterbox), `tools/mp4_to_pmf.py` (empacotador PMF em Python puro) e `tools/template.pmf` (cabeçalho de 2048 bytes derivado do `ICON1.PMF`, com os campos de tamanho e duração zerados, porque o script os grava sempre).

**Saídas por vídeo:**
- `NOME.pmf`: só H.264 baseline, 480×272, sem faixa de áudio. O empacotador é nosso: não usamos mais `autousc`/UMD Stream Composer nem `mps2pmf`. O ffmpeg (com libx264) fica só como codificador.
- `NOME.ogg`: Vorbis, áudio da fonte (D-013, ainda PROPOSTA).
- `NOME.mask`: cinza de 8 bits, 480×272, 130560 bytes, sem cabeçalho. É o **primeiro quadro** do canal alpha (WebM), com o mesmo enquadramento do vídeo.

**Verificado (ambiente de desenvolvimento, não no PSP):**
- Round-trip: MP4 de teste (baseline, 480×272, 90 quadros) → PMF → desmontado. Os slices, o SPS e o PPS são idênticos byte a byte aos do ffmpeg; a ordem do SEI difere, sem efeito na decodificação. Os PTS avançam 3003 ticks por quadro (90000 / 29,97).
- O ffmpeg lê o MPEG-PS sem o cabeçalho PMF (H.264 Constrained Baseline, 480×272, 29,97 fps) e decodifica 90 quadros com MD5 idênticos aos do MP4 original.
- Arquivos reais `005.pmf`/`005.ogg`/`005.mask`: cabeçalho e alinhamento de pacotes corretos; máscara com 130560 bytes; duração do PMF 64,30 s (do fluxo; o campo de duração do **cabeçalho** grava 76,8 s pela fórmula 108 000 ticks/s — ver VIDEO_STRATEGY §9 / E-007) e do OGG 64,32 s.

**Não verificado:**
- Leitura pelo `sceMpeg` no PPSSPP ou no PSP (E3). Estrutura conferida, decodificação no hardware não.
- ~~Máscara estática em todos os quadros~~ **medida na v011** (VIDEO_STRATEGY §10): não é bit-idêntica (0,163 % dos pixels oscilam, 91 % na borda), mas é estável na prática; `framemd5` não serviria (compressão altera bits): usar `Tools/alpha_stability.py`.
- `pmf_toolkit.bat` no Windows/Winlator (só conferido em sintaxe) e `python` disponível no prefixo Wine.

**Enquadramento (decisão em aberto, afeta D-010):**
- *letterbox*: mantém tudo, com barras pretas. Ficou como opção porque as barras aparecem como borda sem conteúdo, e no Android a tela era larga e o jogo posicionava o vídeo de outro jeito.
- *crop* (padrão atual): corte centralizado de 480 colunas. No `005.webm` (960×324) isso descarta 70 px (12%) da região opaca, à esquerda (x 124 a 194 do original), medido com o cálculo do ffmpeg. Na prática, parte do personagem fica fora da tela.
- *bbox* (proposta, não implementada): recortar pela caixa do alpha (x 124..704, 580×324 em `005.webm`) e escalar para 480 de largura (≈480×268). Não perde conteúdo opaco e não deixa barras grandes. Exige detectar a caixa no canal alpha (`cropdetect` sobre o alpha). Já era a ideia de VIDEO_STRATEGY §6.

**Pendências:**
- E3: rodar o PMF no PPSSPP com `sceMpeg` (depende do player mínimo).
- Validar a máscara estática (framemd5 do alpha).
- Decidir o enquadramento (crop com deslocamento, bbox ou letterbox).
- E1: `probe` nos demais vídeos, para saber se todos seguem o mesmo recorte.
- Rota 2 (textura com loop): continua sem o código que a lê (`ExtrasReader`, `VideoRequest`, `VideoTexture.playFromDac`).
- D-010 e D-013 seguem PROPOSTA até o E3.

