#!/usr/bin/env bash
# build_psp.sh — compila o EBOOT.PBP com o PSPSDK (pspdev).
#   PSPDEV=/caminho/pspdev Tools/build_psp.sh [make args]
# Se PSPDEV nao existir, baixa o toolchain oficial (pspdev/pspdev release).
set -eu
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
export PSPDEV="${PSPDEV:-/home/ubuntu/pspdev}"
export PATH="$PSPDEV/bin:$PATH"
if ! command -v psp-gcc >/dev/null; then
  echo "psp-gcc nao encontrado. Baixando pspdev em $PSPDEV ..."
  url=$(curl -s https://api.github.com/repos/pspdev/pspdev/releases/latest \
        | grep -o 'https://[^"]*pspdev-ubuntu-latest-x86_64.tar.gz' | head -1)
  mkdir -p "$(dirname "$PSPDEV")"
  curl -L "$url" | tar xz -C "$(dirname "$PSPDEV")"
fi
cd "$ROOT/PSP/android_psp_compat"
make "$@"
echo
ls -la EBOOT.PBP
echo "pronto: copie EBOOT.PBP para ms0:/PSP/GAME/TCB/ no Memory Stick."
