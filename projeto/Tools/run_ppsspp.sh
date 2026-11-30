#!/usr/bin/env bash
# run_ppsspp.sh — roda o EBOOT.PBP no PPSSPP dentro de um Xvfb (sem tela) e tira screenshot.
#   Tools/run_ppsspp.sh [segundos] [saida.png]
# Requer: Xvfb, mesa (llvmpipe), imagemagick, xdotool e PPSSPP (AppImage extraido em ~/squashfs-root).
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SECS="${1:-15}"; SHOT="${2:-$ROOT/ppsspp_shot.png}"
PPSSPP="${PPSSPP:-$HOME/squashfs-root/AppRun}"
MEM="$HOME/.config/ppsspp/PSP/GAME/TCB"
mkdir -p "$MEM"
cp "$ROOT/PSP/android_psp_compat/EBOOT.PBP" "$MEM/"
# The game reads Android assets through Context_getAssets().
if [ -d "$ROOT/ASSETS/apk/assets" ]; then
  rm -rf "$MEM/assets"
  cp -a "$ROOT/ASSETS/apk/assets" "$MEM/assets"
fi
pgrep -f PPSSPPSDL >/dev/null || (Xvfb :99 -screen 0 1280x720x24 >/tmp/xvfb.log 2>&1 &)
sleep 2
DISPLAY=:99 LIBGL_ALWAYS_SOFTWARE=1 "$PPSSPP" "$MEM/EBOOT.PBP" >/tmp/ppsspp.log 2>&1 &
PPSSPP_PID=$!
sleep "$SECS"
if command -v import >/dev/null 2>&1; then
  DISPLAY=:99 import -window root "$SHOT" 2>/dev/null && echo "screenshot: $SHOT"
elif command -v ffmpeg >/dev/null 2>&1; then
  DISPLAY=:99 ffmpeg -y -loglevel error -f x11grab -video_size 1280x720 -i :99.0 -frames:v 1 "$SHOT" 2>/dev/null && echo "screenshot: $SHOT"
fi
kill "$PPSSPP_PID" 2>/dev/null || true
wait "$PPSSPP_PID" 2>/dev/null || true
echo "--- log (ultimas linhas) ---"; tail -12 /tmp/ppsspp.log
