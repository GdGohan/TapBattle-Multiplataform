#!/usr/bin/env bash
# build_port.sh — regenera PORT_C (Java -> C) e mede o estado da traducao.
#
#   Tools/build_port.sh            traduz tudo e mostra o relatorio
#   Tools/build_port.sh --check    nao traduz; so compila e conta erros por arquivo
#
# Requer: python3 + javalang (venv em $J2C_VENV, padrao /home/ubuntu/venv)
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
JAVA_DIR="${JAVA_DIR:-$ROOT/../java}"
OUT="${OUT:-$ROOT/PORT_C}"
COMPAT="$ROOT/PSP/android_psp_compat/include"
PY="${J2C_VENV:-/home/ubuntu/venv}/bin/python"
# src/ e third_party/ da camada: gles_stereo.h, etc. (sem eles, 5 arquivos falhavam)
CF="-std=gnu99 -Werror=implicit-function-declaration -I$OUT -I$OUT/include -I$COMPAT -I$ROOT/PSP/android_psp_compat/src -I$ROOT/PSP/android_psp_compat/third_party"

if [ "${1:-}" != "--check" ]; then
  echo "== traduzindo $JAVA_DIR -> $OUT"
  # A classe Java legada `string` usa um nome de header próprio para não
  # sombrear <string.h> do compilador C/PSPSDK. Remova artefatos de versões
  # anteriores do tradutor antes de regenerar o diretório.
  rm -f "$OUT/string.h"
  "$PY" "$ROOT/Tools/j2c.py" "$JAVA_DIR" "$OUT" --compat "$COMPAT:$OUT/include" | head -20
  cp "$ROOT/Tools/templates/j2c_runtime.h" "$OUT/" 2>/dev/null
  "$PY" "$ROOT/Tools/patch_psp_network.py"
  "$PY" "$ROOT/Tools/compare_java_c.py" --java-dir "$JAVA_DIR" --port-dir "$OUT"
fi

echo
echo "== compilando (host gcc) e contando erros"
total=0; ok=0; files=0
for f in "$OUT"/*.c; do
  files=$((files+1))
  n=$(gcc -fsyntax-only $CF "$f" 2>&1 | grep -c "error:")
  total=$((total+n))
  [ "$n" = "0" ] && ok=$((ok+1))
  [ "$n" != "0" ] && printf '%6d  %s\n' "$n" "$(basename "$f")"
done
echo "----------------------------------------------------------"
echo "arquivos: $files   sem erro: $ok   erros: $total"
echo "TODOs no codigo: $(grep -o 'J2C_TODO(' "$OUT"/*.c | wc -l)"
