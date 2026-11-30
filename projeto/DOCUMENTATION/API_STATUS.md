# API_STATUS (I=identificada · A=analisada · P=planejada · M=implementada · T=testada)
Legenda de teste: PC = gcc no PC; PSP = psp-gcc/emulador/hardware (nenhum realizado).
| API | I | A | P | M | T |
|---|---|---|---|---|---|
| Handler/Looper/Log/Context/Environment/Prefs | ✔ | ✔ | ✔ | ✔ (camada pré-existente) | PC |
| Bitmap/BitmapFactory/Canvas/Paint | ✔ | ✔ | ✔ | ✔ | PC |
| GLES20/GL10 → sceGu | ✔ | parcial | ✔ | ✔ lógica; `gles_psp.c` não compilado | PC (backend gravador) |
| MediaPlayer/SoundPool/AudioTrack | ✔ | parcial | ✔ | ✔ | PC |
| Input (KeyEvent/MotionEvent) | ✔ | ✔ | ✔ | ✔ (cursor virtual a desativar) | PC |
| View/Widgets/Dialog | ✔ | ✔ | ✔ | ✔ | PC |
| VideoView/MediaCodec | ✔ | ✔ | ✗ | ✗ | — |
| GL_LIGHT/iluminação 3D | ✔ | ✔ | ✔ | ✗ | — |
| java.util/java.io/nio/regex/reflection | ✔ | ✔ | ✗ | parcial (`Fs_*`) | — |
| Wi‑Fi local (java.net.Socket/ServerSocket, TCP) | ✔ | ✔ | ✔ (NETWORK.md) | ✗ | — |
| HttpControl/Smap (jp.co.bandainamcogames) | ✔ | ✔ (decompilado) | ✔ (SMAP_BANDAI.md) | ✗ | — |
| Bluetooth/Downloader/loja online | ✔ | ✔ | excluído | ✗ | — |
| Savedata Utility (PSP) | ✔ | ✗ | ✗ | ✗ | — |
