#!/bin/sh
# Abre o jogo em portateis (ArkOS, muOS, ROCKNIX, Knulli, PortMaster...) e no Raspberry Pi. Fica em roms/ports, ao lado da pasta tapbattle.
D="$(cd "$(dirname "$0")" && pwd)/tapbattle"
cd "$D" || exit 1
# PortMaster: mapeamento dos botoes do aparelho
for c in /opt/system/Tools/PortMaster /opt/tools/PortMaster "${XDG_DATA_HOME:-$HOME/.local/share}/PortMaster" /roms/ports/PortMaster; do
  if [ -f "$c/control.txt" ]; then
    controlfolder=$c; . "$c/control.txt"; [ -f "$c/mod_${CFW_NAME}.txt" ] && . "$c/mod_${CFW_NAME}.txt"
    get_controls 2>/dev/null; export SDL_GAMECONTROLLERCONFIG="$sdl_controllerconfig"; break
  fi
done
case "$(uname -m)" in aarch64|arm64) B=./tapbattle.aarch64 ;; *) B=./tapbattle.armhf ;; esac
[ -e /lib/ld-linux-aarch64.so.1 ] || B=./tapbattle.armhf            # sistema de 32 bits num processador de 64
chmod +x "$B" 2>/dev/null
export TCB_ROOT="$D" TCB_NO_TOUCH=1
exec "$B" --fullscreen "$@" > "$D/saida.txt" 2>&1
