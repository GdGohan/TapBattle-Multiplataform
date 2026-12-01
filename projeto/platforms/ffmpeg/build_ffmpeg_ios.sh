#!/bin/sh
# FFmpeg estatico para iOS (arm64, aparelho):  build_ffmpeg_ios.sh <saida>   (precisa de Xcode)
set -eu
OUT="$1"; HERE="$(cd "$(dirname "$0")" && pwd)"
SDK="$(xcrun --sdk iphoneos --show-sdk-path)"
sh "$HERE/build_ffmpeg.sh" "$OUT" --enable-cross-compile --target-os=darwin --arch=arm64 \
   --cc="xcrun -sdk iphoneos clang" --extra-cflags="-arch arm64 -isysroot $SDK -mios-version-min=12.0" \
   --extra-ldflags="-arch arm64 -isysroot $SDK -mios-version-min=12.0"
