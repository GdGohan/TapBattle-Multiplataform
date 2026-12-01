#!/bin/sh
# Testes no PC (Windows/w64devkit ou Linux). Usa os objetos do build host (Makefile.game_host),
# empacotados em libtcb_host.a, para que os testes enxerguem a camada + PORT_C sem relinkar tudo.
#
#   sh Tools/test_pc.sh [nome_do_teste ...]      (padrao: todos)
#   ASSETS=/caminho/psp/assets sh Tools/test_pc.sh mixer
#
# Pre-requisito: powershell -File Tools/build_pc.ps1 host (Windows) ou make -f Makefile.game_host (Linux).
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
COMPAT="$HERE/../PSP/android_psp_compat"
ASSETS="${ASSETS:-$HERE/../../assets}"
cd "$COMPAT" || exit 2
case "$(uname -s 2>/dev/null)" in
  MINGW*|MSYS*|Windows*) OBJD=hostw_obj; EXE=.exe; LDX="-lws2_32"; INC="-include include/ap_win_compat.h" ;;
  *) OBJD=host_obj; EXE=; LDX=; INC= ;;
esac
[ -n "${OS:-}" ] && [ "$OS" = "Windows_NT" ] && { OBJD=hostw_obj; EXE=.exe; LDX="-lws2_32"; INC="-include include/ap_win_compat.h"; }
CF="-std=gnu99 -m32 -O1 -g -w -Wno-error=int-conversion -Wno-error=incompatible-pointer-types -D_GNU_SOURCE $INC -Iinclude -Ithird_party -Isrc -I../../PORT_C -I../../PORT_C/include"
LIB=libtcb_host.a
if [ ! -f "$LIB" ] || [ -n "$(find "$OBJD" -name '*.o' -newer "$LIB" 2>/dev/null | head -1)" ]; then
  rm -f "$LIB"
  ls "$OBJD"/*.o | grep -v '/host_game.o$' > .objs.txt
  ar rcs "$LIB" $(cat .objs.txt) || exit 2
fi
build() { # build <nome> <fonte>
  gcc $CF "$2" "$LIB" -o "$1$EXE" -lm -lpthread $LDX 2>&1 | grep -E 'error|undefined' && return 1
  return 0
}
fail=0
run() { echo "== $*"; "$@" || { echo "!! FALHOU: $*"; fail=$((fail+1)); }; }
want="${*:-mixer voice audiotrack except sfxmem}"
for t in $want; do
  case "$t" in
    mixer)
      build test_mixer_quality test/test_mixer_quality.c || { fail=$((fail+1)); continue; }
      for f in bgm_00 bgm_03 bgm_09; do run ./test_mixer_quality$EXE "$ASSETS/$f.ogg" 8; done ;;
    audiotrack)
      build test_audiotrack test/test_audiotrack.c || { fail=$((fail+1)); continue; }
      run ./test_audiotrack$EXE ;;
    except)
      build test_except test/test_except.c || { fail=$((fail+1)); continue; }
      run ./test_except$EXE ;;
    sfxmem)
      build test_sfx_mem test/test_sfx_mem.c || { fail=$((fail+1)); continue; }
      run ./test_sfx_mem$EXE ;;
    voice)
      build test_voice test/test_voice.c || { fail=$((fail+1)); continue; }
      run ./test_voice$EXE "$ASSETS" ;;
    *) echo "teste desconhecido: $t"; fail=$((fail+1)) ;;
  esac
done
echo "== falhas: $fail"
exit $fail
