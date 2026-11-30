#!/usr/bin/env python3
"""Compara PORT_C com uma regeneracao do j2c.py, funcao por funcao.

    port_drift.py <PORT_C> <regen>            relatorio
    port_drift.py <PORT_C> <regen> --list     uma linha por funcao divergente (arquivo, funcao, TODOs)

Uma funcao "diverge" quando o texto em PORT_C difere do que o tradutor gera. Cada divergencia
precisa virar (a) correcao no j2c.py ou (b) override explicito em Tools/overrides/, senao
some na proxima traducao.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from c_funcs import split_functions, todo_count  # noqa: E402


def load(p):
    with open(p, encoding='utf-8', errors='replace') as f:
        return f.read()


def main():
    a_dir, b_dir = sys.argv[1], sys.argv[2]
    as_list = '--list' in sys.argv
    files = sorted(f for f in os.listdir(a_dir) if f.endswith('.c') and os.path.exists(os.path.join(b_dir, f)))
    total = 0
    raw_files = []
    for f in files:
        A, B = load(os.path.join(a_dir, f)), load(os.path.join(b_dir, f))
        if A == B:
            continue
        pa, ia = split_functions(A)
        pb, ib = split_functions(B)
        for name, k in ia.items():
            fa = pa[k][2]
            fb = pb[ib[name]][2] if name in ib else None
            if fa == fb:
                continue
            total += 1
            ta, tb = todo_count(fa), (todo_count(fb) if fb is not None else -1)
            if as_list:
                print(f'{f}\t{name}\t{ta}\t{tb}')
        ra = ''.join(p[2] for p in pa if p[0] == 'raw')
        rb = ''.join(p[2] for p in pb if p[0] == 'raw')
        if ra != rb:
            raw_files.append(f)
    if not as_list:
        print(f'funcoes divergentes: {total}')
        print(f'arquivos com diferenca fora de funcoes: {len(raw_files)}: {" ".join(raw_files)}')


if __name__ == '__main__':
    main()
