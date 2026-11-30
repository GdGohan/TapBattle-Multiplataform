# DEPENDENCIES — API Android/Java → PSP
| Original | Uso (arquivos) | Equivalente PSP | Origem da implementação |
|---|---|---|---|
| Activity/Bundle/Intent/Service | 33/18/17 | `main()` + loop | novo |
| Context/Environment/SharedPreferences | 44/17/— | `ms0:/PSP/GAME/...`, arquivo de config | `core.c` existente |
| Handler/Looper | 24/22 | `Looper_loopOnce` por quadro | `core.c` existente |
| Bitmap/BitmapFactory/Canvas/Paint | 30/22/14/12 | stb_image + software/sceGu | `graphics_*.c` existente |
| GLES20/GL10 | 8/13 | sceGu (textura ≤512, pot2) | `gles_*.c` existente (PSP não compilado) |
| MediaPlayer/SoundPool/AudioTrack | 17/6/5 | mixer + sceAudio | `media.c` existente |
| KeyEvent/MotionEvent/InputDevice | 9/12/— | sceCtrl | `view.c` existente (cursor virtual **não** será usado, ver CONTROLS) |
| View/TextView/LinearLayout/ListView/Dialog... | 28/22/18/13/11 | toolkit `android_ui.h` ou menus nativos | `ui_*.c` existente |
| VideoView/MediaCodec/SurfaceTexture | 8/— | **sem equivalente decidido** | pendente |
| Wi‑Fi local (Socket/ServerSocket TCP) | WifiSearch, ConnectionManajer | sceNetApctl + sockets (pspnet_inet), threads sceKernel | **a criar** |
| HttpControl + Smap (SmapaCommon, SignatureActivity, AppInfoManager, JsonConvert, Market/*) | TCBManajer→SmapaCommon.set | módulo GAME/Smap em C (HTTP via sockets; SHA1/RSA/Base64/JSON próprios) | **a criar** |
| Bluetooth, Downloader, NanoHTTPD, loja (OnlineStoreActivity) | vários | excluído | — |
| java.util (ArrayList, HashMap, Arrays, Random...) | 53/28/21 | contêineres em C | **a criar** |
| java.io (File, streams, readers) | 46/30/28 | `sceIo`/stdio | parcial (`Fs_*`) |
| java.nio ByteBuffer, regex, Charset, reflection | 11/11/8/7 | a criar / eliminar | **a criar** |
| java.util.concurrent (Executors, Timer) | 12/6 | sceKernel threads | `concurrent.c` existente |
