#!/bin/sh
# iOS 3.1+ (armv7), sem SDL. Uso, num Mac: sh build.sh <iPhoneOS9.3.sdk> <pasta de saida> [FFmpeg armv7]   -> TapBattle-ios3-unsigned.ipa
# Com o FFmpeg (platforms/ffmpeg/build_ffmpeg_ios.sh <pasta> armv7 <SDK> 3.1) tocam os videos da Historia e as texturas de video.
set -e
SDK=$1; OUT=$2; FF=${3:-}; HERE=$(cd "$(dirname "$0")" && pwd); C=$HERE/../../PSP/android_psp_compat; P=$HERE/../../PORT_C
mkdir -p "$OUT/obj" "$OUT/Payload/tapbattle.app"; OUT=$(cd "$OUT" && pwd)
# O SDK 9.3 do theos nao traz liblaunch.tbd, mas libSystem.tbd o reexporta; o ld da Xcode atual (-ld_classic) para com
# "file not found: /usr/lib/system/liblaunch.dylib for architecture armv7". Remendos no SDK (idempotentes):
#  1) cria um liblaunch.tbd vazio; 2) tira o liblaunch da lista de reexportados de libSystem.tbd;
#  3) esse .tbd tambem nao lista memcpy/memset/strcmp... (existem no libsystem_platform do aparelho): sem eles o link da
#     "Undefined symbols for architecture armv7: _memcpy, _strcmp...". Acrescenta-os aos simbolos de libsystem_platform.tbd.
#  4) idem para memset_pattern16: o clang troca os loops de preenchimento do codigo traduzido (j2c_inflate, PacExtractor,
#     SprExtractor...) por chamadas a ela ("Undefined symbols ... _memset_pattern16"). Ela tambem vive no libsystem_platform
#     do aparelho; ios3_main.m ainda traz uma definicao propria como reserva.
# O sed grava num arquivo novo: no SDK do theos alguns .tbd sao links, e "sed -i" nao edita link.
tbd() { f=$1; shift; sed "$@" "$f" > "$f.novo" && rm -f "$f" && mv "$f.novo" "$f"; }
LL="$SDK/usr/lib/system/liblaunch.tbd"
if [ ! -f "$LL" ]; then
  printf -- '---\narchs:                 [ armv7, armv7s, arm64, i386, x86_64 ]\nplatform:              ios\ninstall-name:          /usr/lib/system/liblaunch.dylib\ncurrent-version:       1\ncompatibility-version: 1\nexports:\n  - archs:              [ armv7, armv7s, arm64, i386, x86_64 ]\n    symbols:            [ ]\n...\n' > "$LL"
fi
if grep -q 'system/liblaunch.dylib' "$SDK/usr/lib/libSystem.tbd"; then
  tbd "$SDK/usr/lib/libSystem.tbd" 's# /usr/lib/system/liblaunch.dylib,##'
fi
PL="$SDK/usr/lib/system/libsystem_platform.tbd"
if ! grep -q '[ ,]_memcpy[ ,]' "$PL"; then
  tbd "$PL" '1,14s/^\(    symbols: *\[\) /\1 _bzero, _memchr, _memcmp, _memcpy, _memmove, _memset, _strchr, _strcmp, _strncmp, /'
fi
if ! grep -q '[ ,]_memset_pattern16[ ,]' "$PL"; then
  tbd "$PL" '1,14s/^\(    symbols: *\[\) /\1 _memset_pattern16, /'
fi
export BASE="-arch armv7 -isysroot $SDK -miphoneos-version-min=3.1 -O2 -w -fno-stack-protector -fno-common -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -DTCB_ES1"
FFLIBS=""; FFINC=""
if [ -n "$FF" ] && [ -f "$FF/lib/libavcodec.a" ]; then
  BASE="$BASE -DTCB_FFMPEG"; FFINC="-I$FF/include"
  FFLIBS="$FF/lib/libavformat.a $FF/lib/libavcodec.a $FF/lib/libswscale.a $FF/lib/libswresample.a $FF/lib/libavutil.a"
fi
export INC="$FFINC -I$C/include -I$C/third_party -I$C/src -I$P -I$P/include" C OUT
# arquivos "Classe$N.c" ficam de fora, como em common.cmake
{ ls "$C"/src/*.c | grep -vE '/(demo_main|game_main|sdl_main|platform_psp|platform_net_psp|platform_osk_psp)\.c$'; ls "$P"/*.c | grep -v '\$'; } > "$OUT/files.txt"
xargs -P 4 -n 1 sh -c 'clang $BASE -std=gnu99 -D_GNU_SOURCE -Wno-error=int-conversion -Wno-error=incompatible-pointer-types \
  -Wno-error=implicit-function-declaration -Wno-error=incompatible-function-pointer-types -include "$C/include/ap_gl_rename.h" $INC -c "$0" -o "$OUT/obj/$(basename "$0" .c).o" || exit 255' < "$OUT/files.txt"
clang $BASE -fno-objc-arc -fno-objc-exceptions $INC -c "$HERE/ios3_main.m" -o "$OUT/obj/ios3_main.o"
clang -arch armv7 -isysroot "$SDK" -miphoneos-version-min=3.1 -nostartfiles -Wl,-ld_classic "$OUT"/obj/*.o $FFLIBS \
  -framework UIKit -framework Foundation -framework CoreFoundation -framework CoreGraphics -framework QuartzCore -framework OpenGLES -framework AudioToolbox \
  -o "$OUT/Payload/tapbattle.app/tapbattle"
cp "$HERE/Info.plist" "$OUT/Payload/tapbattle.app/"; cp "$HERE/../ios/Assets.xcassets/AppIcon.appiconset/icon-120.png" "$OUT/Payload/tapbattle.app/Icon.png"
codesign --force --sign - "$OUT/Payload/tapbattle.app"
otool -L "$OUT/Payload/tapbattle.app/tapbattle"; otool -l "$OUT/Payload/tapbattle.app/tapbattle" | grep -E 'cmd LC_(UNIXTHREAD|MAIN|VERSION|DYLD)'
echo "funcoes do sistema usadas:"; nm -u "$OUT/Payload/tapbattle.app/tapbattle" | tr '\n' ' '
cd "$OUT"; zip -qr TapBattle-ios3-unsigned.ipa Payload
