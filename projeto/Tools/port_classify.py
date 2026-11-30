#!/usr/bin/env python3
"""Classifica cada funcao divergente entre PORT_C (com correcoes manuais) e uma regeneracao do j2c.py.

    port_classify.py <PORT_C> <regen> <saida.tsv>

Decisoes:
  manual    -> a versao da PORT_C tem correcao feita a mao: vira override em Tools/overrides/
  regen     -> o tradutor atual gera algo melhor (a PORT_C tinha um bug de traducao antigo)
  conflito  -> ha sinais dos dois lados: revisao manual obrigatoria
  extra     -> funcao que so existe na PORT_C (auxiliar escrita a mao): vira override
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from c_funcs import split_functions, todo_count  # noqa: E402

# Padroes de bugs de traducao antigos (aparecem na PORT_C e o tradutor atual ja nao gera).
OLD_BUGS = [
    re.compile(r'self->j2c_outer;'),                    # Outer.this.metodo() descartado
    re.compile(r'\(self->j2c_outer = '),                # Outer.this.campo = x virava atribuicao ao ponteiro
    re.compile(r'self->j2c_outer\)\s*\{'),             # while (Outer.this.x) descartado
    re.compile(r'if \("[^"]*"\)'),                      # "lit".equals(x) virava if ("lit")
    re.compile(r'\+= "[^"]*"\)'),                       # x += "lit".length() virava soma de ponteiro
    re.compile(r'\(intptr_t\)\([^()]*\d\.\d+f?\)'),     # literal de ponto flutuante convertido para intptr_t
    re.compile(r'\(intptr_t\)\(3\.14159'),
]
# Sinais de edicao manual (o tradutor nao gera isso).
MANUAL = [
    re.compile(r'/\*(?! J2C_REVIEW)(?! parcial| completo| revisar)'),   # comentario escrito a mao
    re.compile(r'//'),
    re.compile(r'\bap_\w+\('), re.compile(r'\bLog_ef?\('), re.compile(r'\bJ2C_arrfree\('),
    re.compile(r'\bfree\('), re.compile(r'\bstatic\b'), re.compile(r'\bsnprintf\('), re.compile(r'\bstrtol\('),
    re.compile(r'if \(!self\b'), re.compile(r'if \(self == NULL\)'),
    re.compile(r'\bmemmove\(|\bstrstr\(|\bstrlen\('),
    re.compile(r'\(Task\)'), re.compile(r'__PSP__'),
]


def hits(patterns, text):
    return sum(len(p.findall(text)) for p in patterns)


def load(p):
    with open(p, encoding='utf-8', errors='replace') as f:
        return f.read()


def main():
    a_dir, b_dir, out = sys.argv[1], sys.argv[2], sys.argv[3]
    rows = []
    for f in sorted(os.listdir(a_dir)):
        if not f.endswith('.c') or not os.path.exists(os.path.join(b_dir, f)):
            continue
        A, B = load(os.path.join(a_dir, f)), load(os.path.join(b_dir, f))
        if A == B:
            continue
        pa, ia = split_functions(A)
        pb, ib = split_functions(B)
        for name, k in ia.items():
            fa = pa[k][2]
            if name not in ib:
                rows.append((f, name, 'extra', 'so na PORT_C'))
                continue
            fb = pb[ib[name]][2]
            if fa == fb:
                continue
            ta, tb = todo_count(fa), todo_count(fb)
            old_bug = hits(OLD_BUGS, fa) > hits(OLD_BUGS, fb)
            manual = hits(MANUAL, fa) > hits(MANUAL, fb) or ta < tb
            regen_better = old_bug or tb < ta
            if manual and regen_better:
                d = 'conflito'
            elif manual:
                d = 'manual'
            elif regen_better:
                d = 'regen'
            else:
                # Mesmo numero de TODO, sem sinais: diferencas cosmeticas ou de sobrecarga/cast.
                # O tradutor atual e a referencia (e o que sera reproduzido).
                d = 'regen?'
            rows.append((f, name, d, f'todo port={ta} regen={tb} bug_antigo={int(old_bug)}'))
    with open(out, 'w', encoding='utf-8') as fp:
        for r in rows:
            fp.write('\t'.join(r) + '\n')
    from collections import Counter
    c = Counter(r[2] for r in rows)
    print(' '.join(f'{k}={v}' for k, v in sorted(c.items())))


if __name__ == '__main__':
    main()
