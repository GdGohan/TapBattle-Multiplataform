# Android (APK, NDK + SDL2: x86, x86_64, armeabi-v7a, arm64-v8a)
* `res/mipmap-*/ic_launcher.png` 48/72/96/144/192 px. Projeto Gradle: o `android-project` do SDL2 com este `res/`.
* Build: `platforms/android/assemble.sh <SDL2-src> <saida> ["abis"]` (monta o `android-project` do SDL2 com as fontes do jogo e roda
  `gradlew assembleDebug`). Os dados do jogo ficam em `/storage/emulated/0/TapBattle/` (assets/ e font.ttf), nao dentro do APK.
* Touch: o backend `sdl_main.c` converte toques em cliques do cursor do menu; botoes por teclado/gamepad Bluetooth.
* Video (Story/Extra mode): o APK compila **sem** decodificador (o `VideoView` avisa "concluido" e o fluxo segue). Para mp4 use o
  `AMediaCodec` do NDK ou FFmpeg para Android (`-DTCB_FFMPEG` + libav*), ainda nao ligado ao `assemble.sh`.
