# Android (APK, NDK + SDL2: x86, x86_64, armeabi-v7a, arm64-v8a)
* `res/mipmap-*/ic_launcher.png` 48/72/96/144/192 px. Projeto Gradle: o `android-project` do SDL2 com este `res/`.
* Build: `platforms/android/assemble.sh <SDL2-src> <saida> ["abis"]` (monta o `android-project` do SDL2 com as fontes do jogo e roda
  `gradlew assembleDebug`). Os dados do jogo ficam em `/storage/emulated/0/Android/data/com.gdgohan.tapbattle.port/files/` (assets/ e font.ttf), nao dentro do APK.
* Touch: o backend `sdl_main.c` converte toques em cliques do cursor do menu; botoes por teclado/gamepad Bluetooth.
* Video (Story/Extra mode): com `FF_ROOT=<saida de platforms/ffmpeg/build_ffmpeg_android.sh>` o `assemble.sh` liga o FFmpeg estatico
  (`-DTCB_FFMPEG`) e o `VideoView` toca o mp4 direto (o CI faz isso). Sem `FF_ROOT`, ou se o FFmpeg nao compilar, o APK sai **sem**
  decodificador: o `VideoView` avisa "concluido"/erro e o fluxo segue sem imagem. `minSdk` 21 (igual ao FFmpeg e ao `APP_PLATFORM`).

* Gravadores de tela captam o som do jogo: o `assemble.sh` põe `allowAudioPlaybackCapture="true"` no manifesto.

## Controles

Toque na tela ou controle Bluetooth (A toca nos menus e ataca, B é o ki, L toca no ícone do personagem). Tabela completa no `README.md` da raiz.

Câmera e VR: câmera traseira ou frontal e VR de celular. Ver `../CAMERA_VR.md`.
