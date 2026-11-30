#!/bin/bash
# Checagem de compilacao MIPS (Allegrex) da camada android_psp_compat, sem PSPDEV completo.
# Uso: Tools/mips_syntax_check.sh <dir com headers do PSPSDK>
#   headers: git clone --depth 1 https://github.com/pspdev/pspsdk && find pspsdk/src -name "*.h" -exec cp {} <dir>/ \;
#   requer: mipsel-linux-gnu-gcc (apt install gcc-mipsel-linux-gnu)
# Compila cada src/*.c em objeto (-c) — nao linka (faltam libs do PSP). Saida: erros por arquivo.
set -u
PSPINC=${1:?informe o diretorio com os headers do PSPSDK}
ROOT=$(cd "$(dirname "$0")/../PSP/android_psp_compat" && pwd)
cd "$ROOT" || exit 1
fail=0
for f in src/*.c; do
  if mipsel-linux-gnu-gcc -std=gnu99 -c -w -march=mips2 -mabi=32 -D__PSP__ -DPSP \
       -I"$PSPINC" -Iinclude -Ithird_party -Isrc "$f" -o /tmp/$(basename "$f").o 2>/tmp/mips_err.txt; then
    echo "OK    $f"
  else
    echo "ERRO  $f"; head -5 /tmp/mips_err.txt; fail=$((fail+1))
  fi
done
echo "arquivos com erro: $fail"
exit $fail
