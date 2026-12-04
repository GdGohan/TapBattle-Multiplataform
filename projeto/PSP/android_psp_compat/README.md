# Android → PSP (camada de compatibilidade em C)

Reimplementa em C99 **somente as APIs Android que `java__1_.zip` (com.gdgohan.tapbattle.apk) realmente usa**
(levantadas pelos imports e chamadas de método). Convenção: `Classe.metodo()` → `Classe_metodo()`; callbacks = `(função, void* user)`.
`android.jar` do SDK contém só stubs (sem código), por isso nada foi "convertido" dele: as APIs foram **reimplementadas**.

## Módulos
| Arquivo | Cobre |
|---|---|
| `core.c` | `Log`, `SystemClock`, `Handler/Looper/Message`, `Environment`, `Context`, `AssetManager` (list/open/openFd), `SharedPreferences`, `Uri`, `Base64`, `Toast` |
| `graphics_base.c` | `Color`, `Rect/RectF/PointF`, `Bitmap`, `BitmapFactory` (PNG/JPEG/BMP/GIF/TGA), `Bitmap.compress(PNG)`, `Matrix` 2D, `android.opengl.Matrix` |
| `graphics_canvas.c` | `Canvas` (save/restore/translate/scale/rotate/clipRect, drawBitmap/Rect/RoundRect/Circle/Line/Path/Text/NinePatch), `Paint`, `Path`, `Typeface` (TTF via stb_truetype; fallback 8x8 com Latin‑1), `ColorMatrix/Lighting/PorterDuff ColorFilter`, `Linear/RadialGradient`, `PorterDuffXfermode` |
| `view.c` | `KeyEvent`, `MotionEvent` e `Input_*`: PSP → eventos Android; **cursor virtual** (nub move, ✕ = toque) para os menus de toque |
| `media.c` | Mixer 44,1 kHz; `MediaPlayer` (áudio; WAV/OGG/MP3, streaming), `SoundPool`, `AudioTrack`, `AudioManager` |
| `concurrent.c` | `Thread`, `ExecutorService` (newFixedThreadPool/newSingleThreadExecutor), `Timer/TimerTask`, `ScheduledExecutorService`, `AsyncTask`, `CountDownTimer`, `CountDownLatch`, `ReentrantLock`, `AtomicBoolean/Integer/ReferenceArray` |
| `animation.c` | `ValueAnimator`, `ObjectAnimator` (com setter no lugar de reflexão), `AnimatorSet`, `Interpolator`s, e `android.view.animation` (`Alpha/Translate/Rotate/AnimationSet`) para sprites |
| `system.c` | `DisplayMetrics/TypedValue/Configuration`, `Vibrator`, `Runtime`, `Process`, permissões/`PackageInfo`, `StorageManager`, `InputManager/InputDevice`, `ContentUris/ContentResolver` (file://), `ParcelFileDescriptor` → `AssetFileDescriptor_fromPath`, `Fs_*` (copiar/mover/apagar/listar) e `FileAccess_*` (substitui SAF/MediaStore) |
| `ui_view.c` `ui_draw.c` `ui_root.c` | **Toolkit de UI** (`android_ui.h`): `View`, `LinearLayout`, `FrameLayout`, `RelativeLayout`, `ScrollView/HorizontalScrollView`, `TextView`, `Button`, `ImageView`, `SeekBar`, `EditText` (teclado OSK do PSP), `ListView`+`ArrayAdapter`/adapter próprio, `Dialog`/`AlertDialog.Builder`/`ProgressDialog`, `GradientDrawable/BitmapDrawable/StateListDrawable`, `View.animate()` |
| `gles_core.c` + `gles_psp.c` | `GLES20` (estado, texturas, shaders emulados) e `GL10` (pipeline fixo) → `sceGu` |
| `platform_psp.c` / `platform_host.c` | log, relógio, mutex, sceCtrl, thread de áudio / versão para PC (testes) |

## Como integrar
```c
AndroidPSP_init();  GLES_init(480, 272);
Context *ctx = Context_new("ms0:/PSP/GAME/TCB", "com.gdgohan.tapbattle.apk");  // assets/ files/ cache/
InputDispatcher in; Input_init(&in, 480, 272); in.touchEmulation = true; in.onTouch = ...; in.onKey = ...;
for (;;) { Input_poll(&in); Looper_loopOnce(); GLES_beginFrame(); /* desenhar */ GLES_endFrame(); }
```
`make` (PSPSDK) gera o EBOOT; `make -f Makefile.host test` roda os testes no PC.

## Como o shader do jogo vira GU
`Graphics2D`/`GL20` usam shaders triviais (MVP × posição; textura × cor ou cor de vértice). `glGetUniformLocation/AttribLocation`
reconhecem esses nomes; a MVP é aplicada na CPU e o desenho usa `sceGuDrawArray(... GU_TRANSFORM_2D)`.

## Estado de verificação (honesto)
* **Testado no PC** (gcc, ASan+UBSan, 107 + 57 + 31 + 55 verificações, incl. WAV/OGG/MP3 gerados com ffmpeg; threads também no ThreadSanitizer): core, matrizes, Bitmap/PNG, Canvas, Input, lógica GLES (projeção, escala de textura, scissor, GL10) via backend gravador, mixer/MediaPlayer/SoundPool/AudioTrack.
* **NÃO compilado nem executado no PSP/psp-gcc**: `gles_psp.c` (chamadas `sceGu*`), `platform_psp.c` (sceKernel/sceCtrl/sceAudio, threads e semáforos), `Makefile`. Foram escritos pela documentação do PSPSDK; podem exigir pequenos ajustes de include/assinatura.
* Limites do PSP/decisões: textura ≤ 512×512 (maiores são reduzidas) e potência de 2; sem AA nas formas (texto TTF tem AA); `saveLayer` = `save`; Bitmap `ALPHA_8` é guardado como ARGB; `Build_VERSION_SDK_INT` = 0; RAM do PSP (32 MB) — cuidado com bitmaps grandes.
* Ver `UNSUPPORTED.md` para o que não tem equivalente.

## Licenças de terceiros (em `third_party/`)
stb_* (domínio público/MIT), minimp3 (CC0), font8x8 (domínio público).

## Notas de concorrência/animação
* Callbacks de UI (`onPostExecute`, `onProgressUpdate`, `CountDownTimer`, listeners de animação) rodam na thread principal dentro de `Looper_loopOnce()`, que também chama `Animator_tick()`.
* `AsyncTask` é liberado automaticamente após `onPostExecute/onCancelled`. `Timer_cancel()` dentro de uma tarefa do próprio Timer é permitido.
* Atômicos usam o mutex global (o Allegrex do PSP não tem LL/SC). Threads de usuário: prioridade 0x20, pilha 64 KB.
* `View.startAnimation()` não existe sem Views: guarde o `Animation` no sprite e aplique `Animation_getTransformation()` (alpha + Matrix) ao desenhar.

## Notas de sistema/arquivos
* Não há armazenamento com escopo no PSP: `MediaStore`/SAF/`DocumentsContract` **não existem**; use `Fs_*` com caminhos `ms0:/...`. `FileAccess_copy*FromPublicPath` reproduz o `FileAccessHelper` (copia de `ms0:/Documents/...` para o cache).
* `Display_configure(w, h, density)` define o que `getDisplayMetrics()` devolve. O jogo usa dp de celular: com density 1.0 os menus em dp ficam pequenos/grandes demais para 480×272, ajuste ao portar os menus.
* Permissões (`checkSelfPermission`) sempre concedidas; `Build_VERSION_SDK_INT` = 0.

## Toolkit de UI (parte 5)
```c
UiRoot *ui = UiRoot_new(480, 272);
View *root = LinearLayout_new(LinearLayout_VERTICAL);
View *b = Button_new("Jogar"); View_setOnClickListener(b, on_play, NULL);
ViewGroup_addView(root, b, NULL);  UiRoot_setContentView(ui, root);
/* a cada quadro: */
in.onTouch = (void*)... /* encaminhe para UiRoot_dispatchTouch / UiRoot_dispatchKey */
Looper_loopOnce();
if (UiRoot_update(ui)) GLUtils_texImage2D(GL_TEXTURE_2D, 0, UiRoot_getBitmap(ui), 0);   /* reenvia so quando mudou */
/* desenhe a textura como um quad 480x272 com glDrawArrays */
```
* A UI é desenhada por software num Bitmap e só é redesenhada quando algo muda (`UiRoot_update` devolve `true`).
* Entrada: toque (cursor virtual) e D-pad/✕ com foco; ○ (BUTTON_B) fecha diálogo cancelável. Diálogos são modais e escurecem o fundo.
* `EditText` abre o **OSK do sistema** (modal, tela cheia). `ap_plat_osk()` no PSP não foi testado em hardware; no PC use `ap_plat_osk_test_text()`.
* A fonte padrão é a 8×8 embutida; para texto bonito carregue um TTF com `Typeface_createFromFile` e use `TextView_setTypeface`.
* `View_setRotationY` é aproximado (escala horizontal por cos, sem perspectiva) — o que o `SagaCarouselView` precisa. `ImageButton_new()` é um `ImageView` clicável.
* **VideoView NÃO está coberto** (8 arquivos do jogo usam: Video, StoryMode, ExtraModes...): precisa de decisão sobre decodificação de vídeo no PSP.
* Limites conhecidos: sem rotação Z de texto (o jogo só gira views com `setRotationY`); `saveLayer` não existe (alpha de grupo é aplicado por filho); sem fling/inércia na rolagem; foco por D-pad usa distância entre centros (não "feixe" do Android); linhas de lista não são recicladas (listas grandes custam RAM).
* Dialogs criados por `AlertDialogBuilder`/`ProgressDialog` se liberam sozinhos ao fechar; os de `Dialog_new` você libera com `Dialog_free`.

## Memória do tradutor J2C (perfil PSP)

O tradutor gera construtores de objetos por meio de `J2C_OBJECT_CALLOC` e verifica
falha de alocação antes de inicializar campos ou chamar o construtor. O runtime
mantém `calloc` como padrão; projetos que implementem um alocador próprio podem
definir essa macro antes de incluir `j2c_runtime.h` (por exemplo, via um header
forçado pelo compilador). Isso é um ponto de integração para pools/arenas, não uma
redução automática da memória nem um coletor de lixo: a propriedade e a liberação
dos objetos continuam sendo responsabilidade do port.

O perfil também reduz o custo inicial das coleções traduzidas: listas começam com
capacidade 4 (em vez de 8) e mapas com 8 entradas (em vez de 16). Crescimentos de
listas/mapas agora preservam o buffer anterior e falham sem sobrescrever ponteiros
quando `realloc`/`calloc` não consegue memória. `J2CList_newCap` e `J2CMap_new`
tratam falhas parciais sem dereferenciar ponteiros nulos.

Essas alterações melhoram o comportamento sob pressão de memória, mas não tornam
o jogo independente de RAM. Ainda é necessário instrumentar alocações, definir
propriedade/liberação dos objetos gerados e medir o pico real por cena no PSP.


## Otimizacao de pico de RAM em texturas

Para `Bitmap` de ate 512×512, `GLUtils_texImage2D` converte ARGB diretamente
para o buffer ABGR temporario do backend, sem criar um buffer RGBA intermediario.
A conversao preserva a pre-multiplicacao de alfa. Em 512×512, elimina cerca de
1 MiB do pico temporario por upload. Imagens maiores continuam usando o caminho
tiled anterior. Teste isolado: `make -f Makefile.host test-texture-memory`.

## Rodada 11 — áudio, entrada e build no Windows
* **Áudio**: a thread de saída só mistura (trava própria `ap_plat_audio_lock`, sem E/S, sem o mutex global). Streams são
  decodificados adiantado (`Audio_decodeService`/`Audio_decodeThreadLoop`, anel de ~370 ms por voz); OGG/MP3 até 1,5 MB
  ficam comprimidos na RAM. Reamostragem em ponto fixo. No PSP: 3 buffers de saída, thread `ap_adec` (0x16).
* **AudioTrack** com a semântica do Android: `AudioFormat_*`, `AudioFormat_channelCount`, `AudioTrack_writeBytes`
  (`AudioTrack_writeCompat` escolhe por `_Generic`), `flush` sem efeito tocando, `stop` que drena, `pause`, `NULL` seguro.
<<<<<<< HEAD
* **Entrada**: `ap_plat_has_touch()` (PSP: false). `game_main.c` liga o toque emulado só até o jogo criar o cursor
=======
* **Entrada**: `ap_plat_has_touch()` (PSP, PS2 e Dreamcast: false). `game_main.c` liga o toque emulado só até o jogo criar o cursor
>>>>>>> deec5fe (commit)
  (`Utility_whiteBall`); depois o cursor do jogo é o único. `onGenericMotion` envia analógico/direcional ao `GamepadInput`.
* **Windows**: `powershell -File ../../Tools/build_pc.ps1 host|win|tests` usa o w64devkit de `psp/toolchain`.
  Testes: `sh ../../Tools/test_pc.sh mixer audiotrack voice`. Harness: `HOST_NO_TOUCH=1` reproduz a entrada do PSP;
  `HOST_TRACE_TOUCH=a-b` registra toques; `Tools/ppm2png.py` converte as capturas.
* Não compilado com psp-gcc nesta rodada (ver `.github/workflows/build.yml`).* **SDL2 (rodada 11)**: `make -f Makefile.sdl` (ou `Tools/build_pc.ps1 sdl` no Windows) gera o jogo para PC; o mesmo
  código serve Vita/Switch/HTML5 (`projeto/platforms`). Ver `CHANGES_rodada11.md` §11.
<<<<<<< HEAD
* **Vídeo**: `src/tcb_video.c` liga `Video.java` ao player PMF; `gles_psp_set_overlay` desenha por cima do jogo.
=======
* **Vídeo**: `src/tcb_video.c` liga `Video.java` ao player PMF; `gles_psp_set_overlay` desenha por cima do jogo.

## Entrada, câmera e VR
* **Cursor dos menus**: o clique do controle usa o dedo 0, o que os menus clássicos leem. No PC o mouse leva o cursor junto (`TCB_pointer`), então `Z` toca
  onde o mouse aponta.
* **Câmera e VR**: `tcb_camera.c`, `cam_*.c`, `gles_stereo.c` e `xr_openxr.c`. Ver `../../platforms/CAMERA_VR.md`.
* **Download**: `tcb_http.c` (WinHTTP, libcurl do sistema, NSURLSession, `TcbHttp.java`, XMLHttpRequest). Nos consoles `tcb_http_get` devolve NULL. `tcb_dl_*` baixa para arquivo (loja online).
* **Testes no PC**: `TCB_KEYS="quadro:tecla;..."` simula o teclado (`Z`, `Alt+Return`) e o mouse (`@x,y`). Com `TCB_AUTOBATTLE=0 TCB_ENEMY=1`:
  `TCB_PUSH=400` abre os painéis da colisão, `TCB_CLASH=400` os numerados e `TCB_ICON=400` enche a raiva para testar o ícone.
  `TCB_PUSHMIX=90`, junto com `TCB_PUSH`, alterna as cores dos painéis. `TCB_MENU=N` abre o item N do menu principal (5 opções, 6 loja,
  7 sala de música) e `TCB_MENU=99` lista os eventos.
>>>>>>> deec5fe (commit)
