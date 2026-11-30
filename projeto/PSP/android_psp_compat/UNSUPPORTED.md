# Android usado pelo java__1_.zip que NÃO tem equivalente no PSP

Cada chamada abaixo, se feita via esta camada, cai em `ap_unsupported()` (log) ou simplesmente não existe.
O PSP não tem toque, Bluetooth, WebView, shaders nem decodificador de vídeo acessível. O Wi‑Fi local TCP foi adaptado para `pspnet`, mas ainda depende do perfil de access point e de validação no fluxo real do jogo.

| Grupo (imports do java) | Arquivos Java afetados | Situação |
|---|---|---|
| (**Agora cobertos por `android_ui.h`**, ver README) Widgets/Views: `TextView, LinearLayout, FrameLayout, RelativeLayout, ListView, ArrayAdapter, Button, EditText, ImageView, SeekBar, Spinner, Switch, ScrollView, HorizontalScrollView, ImageButton, VideoView, WebView, Gravity, ViewGroup, LayoutInflater`, `AlertDialog, Dialog, ProgressDialog`, drawables (`GradientDrawable, StateListDrawable, NinePatchDrawable, BitmapDrawable, ThreePartDrawable`) | MenuKit, NewMenu, MusicMenu, ListPicker, LoadingOverlay, DebugMenu, OnlineStoreActivity, SagaCarouselView, TournamentBracketView, *Activity | Ainda **fora do toolkit**: `Spinner`, `Switch`, `ImageButton`, `GridView`, `VideoView`, `WebView`, `ThreePartDrawable`/`NinePatchDrawable` como Drawable (use `Canvas_drawNinePatch`), `LayoutInflater`/XML, `ViewPropertyAnimator.translationZ`, `Window`/`WindowManager`. Os menus do jogo (NewMenu, MenuKit...) ainda precisam ser portados para a API em C. |
| Ciclo de vida: `Activity, Bundle, Service, Intent, BroadcastReceiver, Notification*, PendingIntent, ForegroundService` | *Activity, ForegroundService | Sem equivalente: o PSP tem um `main()` e um loop. |
| Bluetooth: `BluetoothAdapter/Device/Socket/ServerSocket` | BluetoothSearch, BluetoothConnect, BluetoothController, BluetoothClientThread, BluetoothServerThread | Sem equivalente PSP usado neste port; permanece TODO. |
| Wi‑Fi local TCP: `WifiSearch`, `ConnectivityManager`, `NetworkInfo`, `java.net.Socket/ServerSocket` | WifiSearch, ConnectionManajer | Adaptado para `sceNetInet` com porta 5000 e blocos de 90 bytes. Menu de seleção, access point e validação entre jogadores ainda pendentes. |
| HTTP/online: `org.apache.http.*`, `OnlineLobbyClient/OnlineManajer/OnlineSearch/OnlineStore*` | Online* | Não portado; depende de serviços externos e HTTP. |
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