#!/usr/bin/env python3
"""Lista as funcoes geradas com locais volatile (try real com setjmp) e o tamanho de cada uma.
    volatile_report.py <PORT_C> [--top N]"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from c_funcs import split_functions  # noqa: E402

d = sys.argv[1]
top = int(sys.argv[sys.argv.index('--top') + 1]) if '--top' in sys.argv else 25
rows = []
for f in sorted(os.listdir(d)):
    if not f.endswith('.c'):
        continue
    pieces, _ = split_functions(open(os.path.join(d, f), encoding='utf-8', errors='replace').read())
    for kind, name, body in pieces:
        if kind == 'fn' and ' volatile ' in body:
            rows.append((body.count('\n'), body.count(' volatile '), body.count('setjmp('), f, name))
rows.sort(reverse=True)
print(f'funcoes com volatile: {len(rows)}')
for lines, vol, sj, f, name in rows[:top]:
    print(f'{lines:7d} linhas {vol:4d} volatile {sj:3d} setjmp  {f}:{name}')
