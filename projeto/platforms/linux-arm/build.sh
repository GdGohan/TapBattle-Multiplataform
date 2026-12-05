#!/bin/sh
# Linux ARM (Raspberry Pi e portateis). Uso, num Debian 11: sh build.sh <aarch64-linux-gnu|arm-linux-gnueabihf> <fontes do SDL2> <pasta de saida>
# O aparelho ja traz o SDL2 dele, ajustado para a tela. Aqui so e preciso um SDL2 "oco", com os nomes das funcoes, para ligar o programa.
set -e
T=$1; SDL=$2; OUT=$3; HERE=$(cd "$(dirname "$0")" && pwd); mkdir -p "$OUT"; OUT=$(cd "$OUT" && pwd)
case $T in aarch64*) ARCH=aarch64; OPT="-O2 -mcpu=cortex-a35" ;; *) ARCH=armhf; OPT="-O2 -march=armv7-a -mfpu=neon-vfpv4 -mtune=cortex-a7" ;; esac
cd "$HERE/../../PSP/android_psp_compat"
cat "$SDL"/include/SDL*.h | tr '\r\n' '  ' | grep -oE 'SDLCALL +SDL_[A-Za-z0-9_]+' | grep -oE 'SDL_[A-Za-z0-9_]+$' | sort -u | sed 's/.*/void &(void) {}/' > "$OUT/stub.c"
$T-gcc -shared -fPIC -Wl,-soname,libSDL2-2.0.so.0 "$OUT/stub.c" -o "$OUT/libSDL2.so"
make -f Makefile.sdl CC=$T-gcc OBJD="$OUT/obj-$ARCH" OUT="$OUT/tapbattle.$ARCH" OPT="$OPT" EXTRA_CF="-fsigned-char -DTCB_RENDER_SCALE=1" \
     SDL_CFLAGS="-I$SDL/include" SDL_LIBS="-L$OUT -lSDL2" LDX="-ldl -Wl,-z,lazy -s" -j"$(nproc)"
$T-objdump -T "$OUT/tapbattle.$ARCH" | grep -oE 'GLIBC_[0-9.]+' | sort -uV | tail -1      # versao minima do sistema do aparelho
