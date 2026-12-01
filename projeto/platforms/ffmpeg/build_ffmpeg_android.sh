#!/bin/sh
# FFmpeg estatico para Android (NDK), uma pasta por ABI:  build_ffmpeg_android.sh <NDK> <saida> ["abis"]   -> <saida>/<abi>/{include,lib}
set -eu
NDK="$1"; OUT="$2"; ABIS="${3:-arm64-v8a armeabi-v7a x86_64}"
HERE="$(cd "$(dirname "$0")" && pwd)"
TC="$NDK/toolchains/llvm/prebuilt/linux-x86_64"
export FFMPEG_WORK="${FFMPEG_WORK:-$(mktemp -d)}"
for abi in $ABIS; do
  case "$abi" in
    arm64-v8a)   arch=aarch64; tgt=aarch64-linux-android21; extra="" ;;
    armeabi-v7a) arch=arm;     tgt=armv7a-linux-androideabi21; extra="--cpu=armv7-a" ;;
    x86_64)      arch=x86_64;  tgt=x86_64-linux-android21; extra="" ;;
    x86)         arch=x86;     tgt=i686-linux-android21; extra="" ;;
    *) echo "abi desconhecida: $abi"; exit 1 ;;
  esac
  sh "$HERE/build_ffmpeg.sh" "$OUT/$abi" --enable-cross-compile --target-os=android --arch="$arch" $extra \
     --cc="$TC/bin/$tgt-clang" --ar="$TC/bin/llvm-ar" --nm="$TC/bin/llvm-nm" --ranlib="$TC/bin/llvm-ranlib" --strip="$TC/bin/llvm-strip"
done
