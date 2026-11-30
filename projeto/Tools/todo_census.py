#!/usr/bin/env python3
"""Censo dos J2C_TODO de um diretorio gerado: por motivo e por (motivo, alvo).

    todo_census.py <dir> [--top N] [--reason TEXTO] [--json saida.json]
"""
import json
import os
import re
import sys
from collections import Counter

TODO_RE = re.compile(r'J2C_TODO\(\s*"((?:[^"\\]|\\.)*)"(?:\s*,\s*"((?:[^"\\]|\\.)*)")?\s*\)')


def census(d):
    by_reason, by_target, by_file = Counter(), Counter(), Counter()
    for fn in sorted(os.listdir(d)):
        if not fn.endswith('.c'):
            continue
        with open(os.path.join(d, fn), encoding='utf-8', errors='replace') as f:
            txt = f.read()
        for m in TODO_RE.finditer(txt):
            why, what = m.group(1), m.group(2) or ''
            by_reason[why] += 1
            by_target[(why, what)] += 1
            by_file[fn] += 1
    return by_reason, by_target, by_file


def main():
    d = sys.argv[1]
    top = int(sys.argv[sys.argv.index('--top') + 1]) if '--top' in sys.argv else 40
    only = sys.argv[sys.argv.index('--reason') + 1] if '--reason' in sys.argv else None
    r, t, f = census(d)
    print(f'TOTAL {sum(r.values())}')
    if only is None:
        for k, v in r.most_common():
            print(f'{v:6d}  {k}')
        print()
        for k, v in f.most_common(25):
            print(f'{v:6d}  {k}')
    print()
    for (why, what), v in t.most_common():
        if only and only not in why:
            continue
        print(f'{v:6d}  {why} | {what}')
        top -= 1
        if top <= 0:
            break
    if '--json' in sys.argv:
        out = sys.argv[sys.argv.index('--json') + 1]
        with open(out, 'w', encoding='utf-8') as fp:
            json.dump({'total': sum(r.values()), 'by_reason': r, 'by_file': f}, fp, ensure_ascii=False, indent=1)


if __name__ == '__main__':
    main()
