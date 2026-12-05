#!/bin/sh
# iOS 3.1+ (armv7), sem SDL. Uso, num Mac: sh build.sh <iPhoneOS9.3.sdk> <pasta de saida>   -> TapBattle-ios3-unsigned.ipa
set -e
SDK=$1; OUT=$2; HERE=$(cd "$(dirname "$0")" && pwd); C=$HERE/../../PSP/android_psp_compat; P=$HERE/../../PORT_C
mkdir -p "$OUT/obj" "$OUT/Payload/tapbattle.app"; OUT=$(cd "$OUT" && pwd)
export BASE="-arch armv7 -isysroot $SDK -miphoneos-version-min=3.1 -O2 -w -fno-stack-protector -fno-common -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -DTCB_ES1"
export INC="-I$C/include -I$C/third_party -I$C/src -I$P -I$P/include" C OUT
# arquivos "Classe$N.c" ficam de fora, como em common.cmake
{ ls "$C"/src/*.c | grep -vE '/(demo_main|game_main|sdl_main|platform_psp|platform_net_psp|platform_osk_psp)\.c$'; ls "$P"/*.c | grep -v '\$'; } > "$OUT/files.txt"
xargs -P 4 -n 1 sh -c 'clang $BASE -std=gnu99 -D_GNU_SOURCE -Wno-error=int-conversion -Wno-error=incompatible-pointer-types \
  -Wno-error=implicit-function-declaration -Wno-error=incompatible-function-pointer-types -include "$C/include/ap_gl_rename.h" $INC -c "$0" -o "$OUT/obj/$(basename "$0" .c).o" || exit 255' < "$OUT/files.txt"
clang $BASE -fno-objc-arc -fno-objc-exceptions $INC -c "$HERE/ios3_main.m" -o "$OUT/obj/ios3_main.o"
clang -arch armv7 -isysroot "$SDK" -miphoneos-version-min=3.1 -nostartfiles -Wl,-ld_classic -Wl,-U,_ap_plat_log_flush -Wl,-U,_ap_plat_log "$OUT"/obj/*.o \
  -framework UIKit -framework Foundation -framework CoreFoundation -framework CoreGraphics -framework QuartzCore -framework OpenGLES -framework AudioToolbox \
  -o "$OUT/Payload/tapbattle.app/tapbattle"
cp "$HERE/Info.plist" "$OUT/Payload/tapbattle.app/"; cp "$HERE/../ios/Assets.xcassets/AppIcon.appiconset/icon-120.png" "$OUT/Payload/tapbattle.app/Icon.png"
codesign --force --sign - "$OUT/Payload/tapbattle.app"
otool -L "$OUT/Payload/tapbattle.app/tapbattle"; otool -l "$OUT/Payload/tapbattle.app/tapbattle" | grep -E 'cmd LC_(UNIXTHREAD|MAIN|VERSION|DYLD)'
echo "funcoes do sistema usadas:"; nm -u "$OUT/Payload/tapbattle.app/tapbattle" | tr '\n' ' '
cd "$OUT"; zip -qr TapBattle-ios3-unsigned.ipa Payload
