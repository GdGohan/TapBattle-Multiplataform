#!/bin/sh
# FFmpeg estatico para iOS (aparelho):  build_ffmpeg_ios.sh <saida> [arch] [SDK] [versao minima]   (precisa de Xcode)
# Sem argumentos extras: arm64, SDK do Xcode, iOS 12. O job ios3 usa: armv7 /tmp/iPhoneOS9.3.sdk 3.1
set -eu
OUT="$1"; HERE="$(cd "$(dirname "$0")" && pwd)"
ARCH="${2:-arm64}"; SDK="${3:-$(xcrun --sdk iphoneos --show-sdk-path)}"; MIN="${4:-12.0}"
CPU="$ARCH"; [ "$ARCH" = armv7 ] && CPU=arm
F="-arch $ARCH -isysroot $SDK -miphoneos-version-min=$MIN"
sh "$HERE/build_ffmpeg.sh" "$OUT" --enable-cross-compile --target-os=darwin --arch=$CPU    --cc="xcrun -sdk iphoneos clang" --extra-cflags="$F" --extra-ldflags="$F"
