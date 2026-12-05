#!/bin/sh
# Monta o projeto Gradle do APK a partir do android-project do SDL2 e compila (debug).
#   platforms/android/assemble.sh <pasta com as fontes do SDL2> <saida> [abis]
# Ex.: platforms/android/assemble.sh /tmp/SDL2-2.30.9 /tmp/apk "arm64-v8a armeabi-v7a x86_64"
# FF_ROOT=<pasta de build_ffmpeg_android.sh>: liga o FFmpeg estatico (mp4 no VideoView). Precisa de: JDK 17, Android SDK (ANDROID_HOME) e NDK (ANDROID_NDK_HOME). Os dados do jogo (assets/, font.ttf) NAO vao no
# APK: copie para /storage/emulated/0/Android/data/com.gdgohan.tapbattle.port/files/ (ver TCB_DEFAULT_ROOT abaixo).
set -eu
SDL="$1"; OUT="$2"; ABIS="${3:-arm64-v8a armeabi-v7a x86_64}"
HERE="$(cd "$(dirname "$0")" && pwd)"; PROJ="$(cd "$HERE/../.." && pwd)"
COMPAT="$PROJ/PSP/android_psp_compat"; PORTC="$PROJ/PORT_C"
rm -rf "$OUT"; mkdir -p "$OUT"; cp -r "$SDL/android-project/." "$OUT/"
mkdir -p "$OUT/app/jni/SDL" "$OUT/app/jni/src"
cp -r "$SDL/include" "$SDL/src" "$SDL/Android.mk" "$SDL/CMakeLists.txt" "$OUT/app/jni/SDL/" 2>/dev/null || cp -r "$SDL/include" "$SDL/src" "$SDL/Android.mk" "$OUT/app/jni/SDL/"
# Android.mk do jogo: camada de compatibilidade (sem os pontos de entrada/PSPSDK) + PORT_C
{
  echo 'LOCAL_PATH := $(call my-dir)'
  echo 'include $(CLEAR_VARS)'
  echo 'LOCAL_MODULE := main'
  echo 'SDL_PATH := ../SDL'
  echo "LOCAL_C_INCLUDES := \$(LOCAL_PATH)/\$(SDL_PATH)/include $COMPAT/include $COMPAT/third_party $COMPAT/src $PORTC $PORTC/include"
  echo 'LOCAL_CFLAGS := -std=gnu99 -O2 -w -D_GNU_SOURCE -DAP_SDL -DTCB_DEFAULT_ROOT=\"/storage/emulated/0/Android/data/com.gdgohan.tapbattle.port/files\"'
  [ -n "$TCB_GLES1_BUILD" ] && echo 'LOCAL_CFLAGS += -DTCB_GLES1'
  echo -n 'LOCAL_SRC_FILES :='
  for f in "$COMPAT"/src/*.c; do
    case "$(basename "$f")" in demo_main.c|game_main.c|platform_psp.c|platform_net_psp.c|platform_osk_psp.c) continue;; esac
    echo " \\"; echo -n "  $f"
  done
  for f in "$PORTC"/*.c; do case "$f" in *'$'*) continue;; esac; echo " \\"; echo -n "  $f"; done
  echo
  if [ -n "${FF_ROOT:-}" ]; then      # FFmpeg estatico por ABI (build_ffmpeg_android.sh): entra no .so, nada a instalar
    echo "ifneq (\$(wildcard $FF_ROOT/\$(TARGET_ARCH_ABI)/lib/libavcodec.a),)"
    echo "LOCAL_CFLAGS += -DTCB_FFMPEG"
    echo "LOCAL_C_INCLUDES += $FF_ROOT/\$(TARGET_ARCH_ABI)/include"
    echo "LOCAL_LDLIBS += $FF_ROOT/\$(TARGET_ARCH_ABI)/lib/libavformat.a $FF_ROOT/\$(TARGET_ARCH_ABI)/lib/libavcodec.a $FF_ROOT/\$(TARGET_ARCH_ABI)/lib/libswscale.a $FF_ROOT/\$(TARGET_ARCH_ABI)/lib/libswresample.a $FF_ROOT/\$(TARGET_ARCH_ABI)/lib/libavutil.a"
    echo "endif"
  fi
  echo 'LOCAL_SHARED_LIBRARIES := SDL2'
  echo 'LOCAL_LDLIBS += -lGLESv1_CM -lGLESv2 -llog -landroid -lm'
  echo 'include $(BUILD_SHARED_LIBRARY)'
} > "$OUT/app/jni/src/Android.mk"
printf 'APP_ABI := %s\nAPP_PLATFORM := android-21\nAPP_STL := c++_static\n' "$ABIS" > "$OUT/app/jni/Application.mk"
# identidade do app e icones
M="$OUT/app/src/main/AndroidManifest.xml"
# So o applicationId muda. As classes Java do SDL continuam em org.libsdl.app (SDLActivity etc.: o nome relativo do manifesto e as funcoes JNI
# Java_org_libsdl_app_* dependem disso); trocar o "namespace"/package fazia o Android procurar com.gdgohan...SDLActivity e o app crashava ao abrir.
# O android-project do SDL 2.30 pode nao ter linha applicationId (o pacote vem do namespace): troca se existir, senao insere em defaultConfig.
G="$OUT/app/build.gradle"
if grep -qE '^[[:space:]]*applicationId' "$G"; then sed -i -E 's/^([[:space:]]*)applicationId.*/applicationId "com.gdgohan.tapbattle.port"/' "$G"
else sed -i -E '0,/defaultConfig[[:space:]]*\{/s//defaultConfig {\n        applicationId "com.gdgohan.tapbattle.port"/' "$G"; fi
grep -q 'applicationId "com.gdgohan.tapbattle.port"' "$G" || { echo "ERRO: applicationId nao aplicado em $G"; exit 1; }
sed -i 's/android:label="[^"]*"/android:label="Tap Battle"/' "$M" 2>/dev/null || true
grep -nE 'applicationId|namespace' "$OUT/app/build.gradle" || true
sed -i 's/minSdkVersion [0-9]*/minSdkVersion 21/' "$OUT/app/build.gradle" 2>/dev/null || true
# Armazenamento: targetSdkVersion 28 mantem o acesso classico a /storage/emulated/0 (Documents/TapBattle) mesmo no Android 11+ (scoped storage so vale
# para quem mira 30+). compileSdk continua o do SDL. O jogo pede READ_EXTERNAL_STORAGE em tempo de execucao (sdl_main.c, por JNI).
sed -i 's/targetSdkVersion [0-9]*/targetSdkVersion 28/' "$OUT/app/build.gradle" 2>/dev/null || true
if ! grep -q 'READ_EXTERNAL_STORAGE' "$M"; then
  sed -i 's#<application#<uses-permission android:name="android.permission.READ_EXTERNAL_STORAGE" /><uses-permission android:name="android.permission.WRITE_EXTERNAL_STORAGE" android:maxSdkVersion="29" /><application android:requestLegacyExternalStorage="true"#' "$M"
fi
grep -n 'targetSdkVersion' "$OUT/app/build.gradle" || echo "AVISO: targetSdkVersion nao encontrado no build.gradle"
grep -n 'EXTERNAL_STORAGE' "$M" || echo "AVISO: permissao nao inserida no manifesto"

sed -i 's/android:screenOrientation="[^"]*"/android:screenOrientation="sensorLandscape"/' "$M" 2>/dev/null || true
# so paisagem (os dois sentidos, pelo sensor) mesmo que o manifesto do SDL nao tenha o atributo; sem reiniciar a atividade ao girar/mudar de tela
grep -q 'android:screenOrientation' "$M" || sed -i 's#<activity#<activity android:screenOrientation="sensorLandscape"#' "$M"
# Gravadores de tela captam o som do jogo (Android 10+): com targetSdk 28 o padrao do sistema e negar.
grep -q 'allowAudioPlaybackCapture' "$M" || sed -i 's#<application#<application android:allowAudioPlaybackCapture="true"#' "$M"
grep -c 'allowAudioPlaybackCapture="true"' "$M" | sed 's/^/captura de audio no manifesto: /'
# Rede: sem INTERNET o socket() falha no Android (EPERM) e o jogo acha que nao ha Wi-Fi (ap_net_local_ip). WIFI/NETWORK_STATE e MULTICAST para o lobby local.
for P in INTERNET ACCESS_NETWORK_STATE ACCESS_WIFI_STATE CHANGE_WIFI_MULTICAST_STATE; do
  grep -q "android.permission.$P\"" "$M" || sed -i "s#<application#<uses-permission android:name=\"android.permission.$P\" /><application#" "$M"
done
grep -c 'permission.INTERNET' "$M" | sed 's/^/permissao INTERNET no manifesto: /'
# Arena no mundo: giroscopio nao pede permissao; so e declarado como opcional (aparelho sem ele continua podendo instalar)
grep -q 'sensor.gyroscope' "$M" || sed -i 's#<application#<uses-feature android:name="android.hardware.sensor.gyroscope" android:required="false" /><application#' "$M"
grep -q 'RECORD_AUDIO' "$M" || sed -i 's#<application#<uses-permission android:name="android.permission.RECORD_AUDIO" /><uses-permission android:name="android.permission.MODIFY_AUDIO_SETTINGS" /><application#' "$M"
# Camera no cenario da luta: classe Java ao lado das do SDL + permissao (pedida so quando a opcao e ligada); aparelho sem camera continua podendo instalar
cp "$HERE/java/TcbCamera.java" "$HERE/java/TcbHttp.java" "$OUT/app/src/main/java/org/libsdl/app/"
grep -q 'permission.CAMERA"' "$M" || sed -i 's#<application#<uses-permission android:name="android.permission.CAMERA" /><uses-feature android:name="android.hardware.camera" android:required="false" /><uses-feature android:name="android.hardware.camera.autofocus" android:required="false" /><application#' "$M"
# tela cheia ate o recorte da camera (notch/furo): layoutInDisplayCutoutMode = SHORT_EDGES (1) no onCreate do SDLActivity; modo imersivo vem do SDL (janela fullscreen)
SA="$OUT/app/src/main/java/org/libsdl/app/SDLActivity.java"
if [ -f "$SA" ] && ! grep -q 'TCB_CUTOUT' "$SA"; then
  sed -i '0,/super.onCreate(savedInstanceState);/s//super.onCreate(savedInstanceState); \/\* TCB_CUTOUT \*\/ if (android.os.Build.VERSION.SDK_INT >= 28) { android.view.WindowManager.LayoutParams tcbLp = getWindow().getAttributes(); tcbLp.layoutInDisplayCutoutMode = 1; getWindow().setAttributes(tcbLp); }/' "$SA"
  grep -q 'TCB_CUTOUT' "$SA" || echo "AVISO: recorte de tela nao aplicado no SDLActivity"
fi
for d in "$HERE"/res/mipmap-*; do cp -r "$d" "$OUT/app/src/main/res/" ; done
( cd "$OUT" && chmod +x gradlew && ./gradlew --no-daemon assembleDebug )
find "$OUT/app/build/outputs/apk" -name '*.apk' -print
