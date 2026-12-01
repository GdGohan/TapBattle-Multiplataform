#!/bin/sh
# FFmpeg estatico para consoles homebrew (toolchain gcc bare-metal/newlib). MELHOR ESFORCO: se falhar, o chamador compila sem FFmpeg
# e o VideoView pula o video.
#   build_ffmpeg_console.sh <saida> <cross-prefix> <arch> [cpu] [args extras]
# Ex.: Switch  build_ffmpeg_console.sh /tmp/ff aarch64-none-elf- aarch64 cortex-a57
#      Wii U   build_ffmpeg_console.sh /tmp/ff powerpc-eabi- ppc
#      3DS     build_ffmpeg_console.sh /tmp/ff arm-none-eabi- arm mpcore
#      Vita    build_ffmpeg_console.sh /tmp/ff arm-vita-eabi- arm cortex-a9
#      PS2     build_ffmpeg_console.sh /tmp/ff mips64r5900el-ps2-elf- mips r5900
set -eu
OUT="$1"; CP="$2"; ARCH="$3"; CPU="${4:-}"
if [ $# -ge 4 ]; then shift 4; else shift $#; fi
HERE="$(cd "$(dirname "$0")" && pwd)"
CPU_ARG=""; [ -n "$CPU" ] && CPU_ARG="--cpu=$CPU"
sh "$HERE/build_ffmpeg.sh" "$OUT" --enable-cross-compile --target-os=none --arch="$ARCH" $CPU_ARG --cross-prefix="$CP"    --disable-pthreads --disable-w32threads --disable-os2threads --disable-runtime-cpudetect --disable-iconv --disable-zlib --disable-bzlib    --disable-lzma "$@"
