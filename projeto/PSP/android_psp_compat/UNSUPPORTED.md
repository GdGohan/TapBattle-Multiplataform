# Android usado pelo java__1_.zip que NÃO tem equivalente no PSP

Cada chamada abaixo, se feita via esta camada, cai em `ap_unsupported()` (log) ou simplesmente não existe.
O PSP não tem toque, Bluetooth, WebView, shaders nem decodificador de vídeo acessível. O Wi‑Fi local TCP foi adaptado para `pspnet`, mas ainda depende do perfil de access point e de validação no fluxo real do jogo.

| Grupo (imports do java) | Arquivos Java afetados | Situação |
|---|---|---|
| (**Agora cobertos por `android_ui.h`**, ver README) Widgets/Views: `TextView, LinearLayout, FrameLayout, RelativeLayout, ListView, ArrayAdapter, Button, EditText, ImageView, SeekBar, Spinner, Switch, ScrollView, HorizontalScrollView, ImageButton, VideoView, WebView, Gravity, ViewGroup, LayoutInflater`, `AlertDialog, Dialog, ProgressDialog`, drawables (`GradientDrawable, StateListDrawable, NinePatchDrawable, BitmapDrawable, ThreePartDrawable`) | MenuKit, NewMenu, MusicMenu, ListPicker, LoadingOverlay, DebugMenu, OnlineStoreActivity, SagaCarouselView, TournamentBracketView, *Activity | Ainda **fora do toolkit**: `Spinner`, `Switch`, `ImageButton`, `GridView`, `VideoView`, `WebView`, `ThreePartDrawable`/`NinePatchDrawable` como Drawable (use `Canvas_drawNinePatch`), `LayoutInflater`/XML, `ViewPropertyAnimator.translationZ`, `Window`/`WindowManager`. Os menus do jogo (NewMenu, MenuKit...) ainda precisam ser portados para a API em C. |
| Ciclo de vida: `Activity, Bundle, Service, Intent, BroadcastReceiver, Notification*, PendingIntent, ForegroundService` | *Activity, ForegroundService | Sem equivalente: o PSP tem um `main()` e um loop. |
| Bluetooth: `BluetoothAdapter/Device/Socket/ServerSocket` | BluetoothSearch, BluetoothConnect, BluetoothController, BluetoothClientThread, BluetoothServerThread | Sem equivalente PSP usado neste port; permanece TODO. |
| Wi‑Fi local TCP: `WifiSearch`, `ConnectivityManager`, `NetworkInfo`, `java.net.Socket/ServerSocket` | WifiSearch, ConnectionManajer | Adaptado para `sceNetInet` com porta 5000 e blocos de 90 bytes. Menu de seleção, access point e validação entre jogadores ainda pendentes. |
| HTTP/online: `org.apache.http.*`, `OnlineLobbyClient/OnlineManajer/OnlineSearch` | Online* | Não portado; depende de serviços externos e HTTP. A loja online tem versão própria (`java/OnlineStore.java` + `tcb_http.c`). |
| Vídeo: `MediaCodec, MediaCodecList, MediaFormat, MediaCodecInfo, android.media.Image, SurfaceTexture, GLES11Ext (TEXTURE_EXTERNAL_OES), VideoView, MediaPlayer.setSurface` | Video, VideoTexture, WebmAlpha, VideoLog | Sem decoder de vídeo. `MediaPlayer` aqui é só áudio. |
| Shaders GLSL próprios | VideoTexture (e qualquer shader novo) | Só os shaders conhecidos de `Graphics2D`/`GL20` são emulados (ver `android_gles.h`). Iluminação (`GL_LIGHT0`, `glLightfv`) não é emulada. |
| Cobertos em `system.c`: `ContentUris`, `StorageManager`, `ParcelFileDescriptor.dup`, `PackageManager/PackageInfo`, `UiModeManager`, `KeyguardManager`, `InputManager/InputDevice`, `Vibrator` (no-op), `DisplayMetrics`, `Configuration`, `Manifest.permission` | FileAccessHelper, Video, SoundEffect, GamepadInput | Ver README. |
| **Sem equivalente**: `MediaStore` (consultas/`Cursor`), `DocumentsContract`, `Intent.ACTION_OPEN_DOCUMENT_TREE`/`takePersistableUriPermission` (SAF), `ContentResolver.query`, `DownloadManager`, `Settings`, `WindowManager.LayoutParams`/`Window`/`WindowInsets` | FileAccessHelper (consultas), AndroidData (SAF), Downloader, janelas | No PSP o acesso é direto: `Fs_*`/`FileAccess_*` substituem a lógica de SAF/MediaStore. |
| `ViewPropertyAnimator` (`view.animate()...`), `View.startAnimation`, `LayoutAnimation` | MenuKit, XMLBattleAnimationEngine | Dependem de `View`: entram na fase de widgets. `ValueAnimator/AnimatorSet/Animation/Interpolator` já existem (animation.c). |
| `android.graphics.Movie`, `Surface`, `SurfaceView/SurfaceHolder`, `GLSurfaceView`, `EGLConfig` | AndroidGLView | Substituídos por `GLES_init/GLES_beginFrame/GLES_endFrame`. |
| `Thread.interrupt()`, `Future`/`Callable`/`invokeAll`, `ExecutorService.submit` com retorno | — | Não usados pelo código atual (só `execute`). |
| `Context.getResources()` / R.* | vários | Sem recursos Android: carregue arquivos de `assets/`. |

## Não coberto por pedido: `java.*`
A camada cobre só `android.*` (e `javax.microedition.khronos`/GLES). Ainda precisam de equivalente em C: `ArrayList, HashMap, HashSet, ByteBuffer/FloatBuffer…, regex, Charset, ZipInputStream/Inflater, Executors/Timer, reflection, Random, SimpleDateFormat`. E o próprio código do jogo (TCBManajer.java ≈ 1,3 MB) **não foi convertido**.

## Correção (VideoView)
`VideoView` é usado de verdade (Video.java, StoryMode, StoryMenuModels, StoryRepository, ExtraModes, CharT, Swap, BackDestruction). **Não está no toolkit** e é a maior lacuna restante. `Spinner`/`Switch` só aparecem em `com/lotas/bluetoothchat` (módulo Bluetooth, fora de escopo); `ImageButton` é só um campo em OnlineStoreActivity; `GridView` não é usado.

## Rodada 11
* `AudioFormat` (canais/codificação) e as sobrecargas de `AudioTrack.write` agora existem; só PCM 16 bits é aceito
  (`ENCODING_PCM_8BIT`/`FLOAT` → `newCompat` devolve `NULL`, como um AudioTrack não inicializado).
* Toque: o PSP não tem; o cursor do controle do jogo (`WhiteBallController`) substitui o toque nos menus.
* Continuam sem equivalente: Bluetooth, WebView, SAF/MediaStore/DocumentsContract, Activity/Service/Notification,
  MediaCodec (vídeo WebM), FBO (`offscreen`).
## JavaME (Nokia S40, MIDP 2.1) — fora do pipeline C, possível como projeto à parte
* O pipeline deste repositório gera **C** (Java → j2c.py → PORT_C → camada compat); um aparelho JavaME só executa
  bytecode CLDC/MIDP, então nenhum binário daqui roda nele. O caminho seria outro: adaptar o **Java original** a
  MIDP (trocar a camada Android por `javax.microedition.lcdui`/`Canvas`, MMAPI, JSR-75), não traduzir para C.
* RAM: um S40 com 64 MB de RAM total não dá 64 MB ao MIDlet. O limite que importa é o **heap Java do MIDlet**, que o
  firmware fixa por modelo (bem abaixo da RAM total); conferir na especificação do aparelho-alvo. Medido no PC:
  heap do jogo traduzido ~5,3 MB vivos / 7,4 MB de pico no título, **mais** as texturas decodificadas (cartas,
  personagens, fundos) — no PSP o menu ocupa ~33 MB somando tudo.
* Outras barreiras do MIDP 2.1 no S40: sem OpenGL ES (desenho 2D por software; `drawRegion` só gira em 90° e espelha,
  sem escala livre), áudio sem OGG (converter para MP3/AAC/AMR), tela típica 240x320, e os 92 MB de `assets/` teriam
  de ficar no cartão de memória (JSR-75 FileConnection), não no JAR.
* Conclusão: só como versão reduzida (texturas menores, menos cenas carregadas) e com uma camada MIDP escrita à mão.

- **JavaME:** há duas versões fora do pipeline C. `projeto/platforms/javame-m3g` é o Java de 2013 em MIDP 2.1 + M3G, sem rede, loja nem Bluetooth.
  `projeto/platforms/javame` é uma versão reduzida para celulares sem M3G: sem cartas, história, loja, transformações e rede.
- **Linux ARM e iOS 3:** sem vídeos da História.
