#!/usr/bin/env python3
"""Dump minimo de .class: campos (com ConstantValue), metodos e strings/constantes. Uso: classdump.py A.class [...]"""
import struct, sys
def parse(path):
    d = open(path, 'rb').read(); p = 8
    n = struct.unpack('>H', d[p:p+2])[0]; p += 2
    cp = [None]*n; i = 1
    while i < n:
        t = d[p]; p += 1
        if t == 1:
            l = struct.unpack('>H', d[p:p+2])[0]; cp[i] = ('utf8', d[p+2:p+2+l].decode('utf8', 'replace')); p += 2+l
        elif t in (3, 4): cp[i] = ('int' if t == 3 else 'float', struct.unpack('>i' if t == 3 else '>f', d[p:p+4])[0]); p += 4
        elif t in (5, 6): cp[i] = ('long' if t == 5 else 'double', struct.unpack('>q' if t == 5 else '>d', d[p:p+8])[0]); p += 8; i += 1
        elif t in (7, 8, 16, 19, 20): cp[i] = ('ref', struct.unpack('>H', d[p:p+2])[0]); p += 2
        elif t in (9, 10, 11, 12, 17, 18): cp[i] = ('ref2', struct.unpack('>HH', d[p:p+4])); p += 4
        elif t == 15: cp[i] = ('mh', d[p:p+3]); p += 3
        i += 1
    u = lambda k: cp[k][1] if cp[k] else None
    p += 6; ni = struct.unpack('>H', d[p:p+2])[0]; p += 2 + 2*ni
    out = {'fields': [], 'methods': []}
    for kind in ('fields', 'methods'):
        c = struct.unpack('>H', d[p:p+2])[0]; p += 2
        for _ in range(c):
            acc, nm, ds, ac = struct.unpack('>HHHH', d[p:p+8]); p += 8; val = None
            for _ in range(ac):
                an, al = struct.unpack('>HI', d[p:p+6]); 
                if u(an) == 'ConstantValue': val = cp[struct.unpack('>H', d[p+6:p+8])[0]]
                p += 6 + al
            if val and val[0] == 'ref': val = ('str', u(val[1]))
            out[kind].append((hex(acc), u(nm), u(ds), val[1] if val else None))
    out['strings'] = [u(x[1]) for x in cp if x and x[0] == 'ref' and cp[x[1]] and cp[x[1]][0] == 'utf8']
    return out
for f in sys.argv[1:]:
    r = parse(f); print('==', f)
    for x in r['fields']: print(' F', *x)
    for x in r['methods']: print(' M', *x[:3])
    print(' S', r['strings'][:40])
