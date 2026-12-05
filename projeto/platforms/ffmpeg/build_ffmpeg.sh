#!/bin/sh
# FFmpeg MINIMO e ESTATICO para o VideoView/Story mode e as texturas de video (mp4 e webm: h264, vp8, vp9, aac, mp3). Entra no binario final de
# cada plataforma: ninguem precisa instalar o FFmpeg. So LGPL (sem --enable-gpl/--enable-nonfree); como e estatico, quem distribuir o
# binario deve oferecer os objetos para relink ou trocar para ligacao dinamica (ver https://ffmpeg.org/legal.html).
#
#   build_ffmpeg.sh <prefixo de instalacao> [argumentos extras do ./configure...]
#
# Exemplos (o CI usa estes):
#   Linux/macOS:  build_ffmpeg.sh /tmp/ff
#   Windows (mingw cross): build_ffmpeg.sh /tmp/ff --enable-cross-compile --target-os=mingw32 --arch=i686 --cross-prefix=i686-w64-mingw32-
#   Android:      build_ffmpeg.sh /tmp/ff/arm64-v8a --enable-cross-compile --target-os=android --arch=aarch64 --cc=$CC --ar=$AR ...
# Variaveis: FFMPEG_VERSION (padrao 6.1.1), FFMPEG_SRC (pasta de fontes ja baixada).
# Saida: <prefixo>/include/libav*, <prefixo>/lib/libav*.a libsw*.a e <prefixo>/lib/pkgconfig/*.pc. Falha => o chamador compila
# sem FFmpeg e o VideoView apenas pula o video.
set -eu
PREFIX="$1"; shift
VER="${FFMPEG_VERSION:-6.1.1}"
WORK="${FFMPEG_WORK:-$(mktemp -d)}"
SRC="${FFMPEG_SRC:-}"
if [ -z "$SRC" ]; then
  if [ ! -d "$WORK/ffmpeg-$VER" ]; then
    echo "baixando FFmpeg $VER"
    curl -fL --retry 3 -o "$WORK/ffmpeg.tar.xz" "https://ffmpeg.org/releases/ffmpeg-$VER.tar.xz"
    tar -xJf "$WORK/ffmpeg.tar.xz" -C "$WORK"
  fi
  SRC="$WORK/ffmpeg-$VER"
fi
mkdir -p "$WORK/build-$$" "$PREFIX"
cd "$WORK/build-$$"
"$SRC/configure" --prefix="$PREFIX" \
  --disable-everything --disable-programs --disable-doc --disable-debug --disable-network --disable-autodetect \
  --disable-avdevice --disable-avfilter --disable-postproc \
  --enable-avformat --enable-avcodec --enable-avutil --enable-swscale --enable-swresample \
  --enable-protocol=file \
  --enable-demuxer=mov --enable-demuxer=mp3 --enable-demuxer=matroska \
  --enable-parser=h264 --enable-parser=aac --enable-parser=aac_latm --enable-parser=mpegaudio --enable-parser=vp8 --enable-parser=vp9 \
  --enable-decoder=h264 --enable-decoder=aac --enable-decoder=aac_latm --enable-decoder=mp3 --enable-decoder=mp3float --enable-decoder=vp8 --enable-decoder=vp9 \
  --disable-shared --enable-static --enable-pic --enable-small --disable-asm \
  "$@"
make -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)"
make install
echo "FFmpeg instalado em $PREFIX"
