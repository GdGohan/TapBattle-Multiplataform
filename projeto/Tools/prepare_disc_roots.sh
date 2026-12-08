#!/usr/bin/env bash
# Prepara as árvores de disco usadas pelas imagens PS2 (ISO) e Dreamcast (CDI).
#
# uso: prepare_disc_roots.sh <disco-lowmem> <saida>
#
# Gera:
#   <saida>/base/                 cópia da base SEM assets/Mods, quando existe ao menos um mod
#                                 com assets/ (a imagem base não pode carregar os mods).
#   <saida>/mods/<hash>/          uma árvore por mod: a base inteira, com os arquivos de
#                                 <mod>/assets/ sobrepostos por caminho, sem assets/Mods.
#   <saida>/mods.tsv             linhas "<hash><TAB><id do mod>" para o job nomear as imagens.
#
# A origem (<disco-lowmem>) nunca é alterada. Sem mods com assets/, só <saida>/base é gerado,
# com a árvore inteira (sem remover nada).
set -euo pipefail

DISC="${1:?uso: prepare_disc_roots.sh <disco-lowmem> <saida>}"
OUT="${2:?uso: prepare_disc_roots.sh <disco-lowmem> <saida>}"

if [ ! -d "$DISC" ]; then
  echo "erro: disco não encontrado: $DISC" >&2
  exit 1
fi

rm -rf "$OUT"
mkdir -p "$OUT/mods"
: > "$OUT/mods.tsv"

shopt -s nullglob
have_mods=0
for MOD_DIR in "$DISC"/assets/Mods/*/; do
  [ -d "$MOD_DIR/assets" ] || continue
  have_mods=1
  MOD_ID="$(basename "$MOD_DIR")"
  MOD_HASH="$(printf '%s' "$MOD_ID" | sha256sum | cut -c1-8)"
  ROOT="$OUT/mods/$MOD_HASH"

  mkdir -p "$ROOT"
  cp -a "$DISC/." "$ROOT/"
  # Sobreposição: arquivos do mod substituem os de mesmo caminho; os da base permanecem.
  cp -a "$MOD_DIR/assets/." "$ROOT/assets/"
  rm -rf "$ROOT/assets/Mods"
  printf '%s\t%s\n' "$MOD_HASH" "$MOD_ID" >> "$OUT/mods.tsv"
done

mkdir -p "$OUT/base"
cp -a "$DISC/." "$OUT/base/"
if [ "$have_mods" = 1 ]; then
  rm -rf "$OUT/base/assets/Mods"
fi

echo "árvores: base$( [ "$have_mods" = 1 ] && echo " (sem Mods)") + $(wc -l < "$OUT/mods.tsv") mod(s)"
