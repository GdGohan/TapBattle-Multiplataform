#!/usr/bin/env python3
"""Adaptacoes explicitas aplicadas DEPOIS do j2c.py (camada "overrides").

O tradutor e a origem do codigo; o que ele ainda nao sabe gerar fica registrado aqui, por
arquivo, em vez de ser editado direto na PORT_C (onde sumiria na proxima traducao).

Estrutura de Tools/overrides/<arquivo gerado>/:
    functions/<Funcao>.c   texto completo da funcao (com o comentario que a precede). Substitui a
                           funcao gerada de mesmo nome; se ela nao existir, e acrescentada ao fim.
    edits.json             {"prelude": "...", "replace": [[velho, novo], ...],
                            "struct_fields": ["Thread *worker;", ...], "append": ["void X(void);", ...]}
                           prelude: inserido logo apos `#include "j2c_all.h"` (.c)
                           replace: troca exata (cada `velho` precisa existir, senao e erro)
                           struct_fields: campos acrescentados no fim do typedef struct (.h)
                           append: linhas acrescentadas antes do #endif final (.h)
    README.md              por que a adaptacao existe (obrigatorio ao criar uma nova)

Comandos:
    port_overrides.py apply   <dir_gerado> [--overrides DIR]
    port_overrides.py extract <PORT_C> <regen> <classify.tsv> [--overrides DIR]   (migracao unica)
    port_overrides.py check   <dir_gerado> <PORT_C>                               (diferenca residual)
"""
import difflib
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from c_funcs import split_functions  # noqa: E402

DEFAULT_DIR = os.path.join(HERE, 'overrides')
STATUS = re.compile(r'^/\* (parcial|completo|revisar): .*\*/\s*$')


def _is_comment_line(line):
    s = line.strip()
    return bool(s) and (s.startswith('/*') or s.startswith('*') or s.startswith('//') or s.endswith('*/'))


def _dedupe_comments(raw):
    """Tira o comentario de cabecalho repetido em sequencia.

    O texto do override ja traz o comentario da funcao e o arquivo gerado tambem: sem isto, cada
    aplicacao empilha mais uma copia do mesmo bloco (foi o que encheu TCBManajer.c, Video.c...)."""
    lines = raw.splitlines(keepends=True)
    out, last = [], None                       # last = texto do ultimo bloco, se ele for comentario
    i = 0
    while i < len(lines):
        if lines[i].lstrip().startswith(('/*', '//')):
            j = i + 1
            if lines[i].lstrip().startswith('/*'):
                while j < len(lines) and not lines[j].rstrip().endswith('*/'):
                    j += 1
                j += 1
            blk = ''.join(lines[i:j])
            if last is not None and last.strip() == blk.strip():
                i = j
                continue
            out.append(blk)
            last = blk
            i = j
        else:
            out.append(lines[i])
            if lines[i].strip():
                last = None
            i += 1
    res = ''.join(out)
    return res + '\n' if out and not res.endswith('\n') else res


def _drop_repeated_functions(text):
    """Sem a mesma funcao definida duas vezes: fica a ultima (a que esta junto do codigo que a usa).

    Um override pode trazer auxiliares junto (`static mk_grad` antes de MenuKit_pressable). Se o
    auxiliar ja existe como pedaco proprio, a substituicao deixaria os dois no arquivo."""
    pieces = split_functions(text)[0]
    last = {}
    for i, p in enumerate(pieces):
        if p[0] == 'fn':
            last[(p[1], p[2])] = i
    drop = {i for i, p in enumerate(pieces) if p[0] == 'fn' and last[(p[1], p[2])] != i}
    return ''.join(p[2] for i, p in enumerate(pieces) if i not in drop)


def read(p):
    with open(p, encoding='utf-8', errors='replace') as f:
        return f.read()


def write(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'w', encoding='utf-8', newline='\n') as f:
        f.write(t)


# ------------------------------------------------------------------ apply
def apply_file(path, odir):
    txt = read(path)
    orig = txt
    edits_p = os.path.join(odir, 'edits.json')
    edits = json.loads(read(edits_p)) if os.path.exists(edits_p) else {}
    fdir = os.path.join(odir, 'functions')
    if os.path.isdir(fdir):
        pieces, index = split_functions(txt)
        pieces = list(pieces)
        extra = []
        preambles = []                       # variaveis/extern que o override declara antes da funcao
        for fn in sorted(os.listdir(fdir)):
            if not fn.endswith('.c'):
                continue
            name = fn[:-2]
            body = read(os.path.join(fdir, fn))
            body = body.rstrip('\n') + '\n'          # uma quebra no fim: linha em branco a mais cresceria a cada passagem
            # Linhas de codigo antes da 1a funcao (ex.: `extern X *g;`) nao sao funcao: ficam uma vez
            # so no topo. Sem isto, cada substituicao recolocava a declaracao no meio do arquivo.
            bpieces = split_functions(body)[0]
            head = ''.join(p[2] for p in bpieces if p[0] == 'raw')
            code = [l for l in head.splitlines(keepends=True)
                    if l.strip() and not l.strip().startswith(('/*', '*', '//'))]
            if code:
                preambles.extend(code)
                body = ''.join(p[2] for p in bpieces if p[0] == 'fn')
            if name in index:
                k = index[name]
                # O comentario de cabecalho manual (se houver) vem no override; remove o que o gerado deixou logo acima
                # (o status e, as vezes, um comentario manual repetido do proprio override).
                pieces[k] = ('fn', name, body)
                first = next((l.strip() for l in body.splitlines() if l.strip()), '')
                if k > 0 and pieces[k - 1][0] == 'raw' and first.startswith(('/*', '//')):
                    lines = pieces[k - 1][2].splitlines(keepends=True)
                    while lines and _is_comment_line(lines[-1]):
                        lines = lines[:-1]
                    pieces[k - 1] = ('raw', None, ''.join(lines))
            else:
                extra.append(body)
        txt = ''.join(_dedupe_comments(p[2]) if p[0] == 'raw' else p[2] for p in pieces)
        txt = _drop_repeated_functions(txt)
        if preambles:
            preambles = [l for l in preambles if l.strip() not in txt]
            if preambles:
                extra = preambles + extra
        if extra:
            # Funcoes que so existem no override (auxiliares escritas a mao, quase sempre `static`):
            # entram antes do codigo gerado, que as usa. O prelude (abaixo) fica acima delas.
            # Prototipos antes das definicoes: a ordem dos arquivos (alfabetica) nao importa.
            protos = []
            for body in extra:
                for p in split_functions(body)[0]:
                    if p[0] == 'fn':
                        # Assinatura -> prototipo: tira o comentario da linha e corta na chave.
                        # (Uma funcao de uma linha so `void f(void) { g(); }` tambem vira `void f(void);`.)
                        sig = p[2].splitlines()[0].rstrip()
                        sig = re.sub(r'/\*.*?\*/', '', sig).rstrip()
                        protos.append(re.sub(r'\{.*$', ';', sig).rstrip())
            # Idempotente: o auxiliar que ja esta no arquivo (de uma aplicacao anterior) nao entra de novo.
            protos = [x for x in protos if x not in txt]
            extra = [b for b in extra if b.strip() and b.strip() not in txt]
            block = ('\n' + '\n'.join(protos) + '\n\n' if protos else '') + (''.join(extra) if extra else '')
            anchor = '#include "j2c_all.h"\n'
            i = txt.find(anchor)
            if i < 0:
                txt = txt.rstrip('\n') + '\n' + block
            else:
                i += len(anchor)
                txt = txt[:i] + block + txt[i:]
            txt = _drop_repeated_functions(txt)
    for old, new in edits.get('replace', []):
        if new in txt and (old not in txt or old in new):
            continue                     # ja aplicado (o `velho` e prefixo do `novo`, ou sumiu)
        if old not in txt:
            raise SystemExit(f'override: trecho nao encontrado em {os.path.basename(path)}: {old[:80]!r}')
        txt = txt.replace(old, new, 1)
    if edits.get('prelude') and edits['prelude'].rstrip('\n') not in txt:   # idempotente (apply repetido)
        anchor = '#include "j2c_all.h"\n'
        i = txt.find(anchor)
        if i < 0:
            raise SystemExit(f'override: {os.path.basename(path)} sem #include "j2c_all.h"')
        i += len(anchor)
        txt = txt[:i] + edits['prelude'].rstrip('\n') + '\n' + txt[i:]
    if edits.get('struct_fields'):
        m = list(re.finditer(r'\n\}\s*([A-Za-z_]\w*)\s*;', txt))
        base = os.path.splitext(os.path.basename(path))[0]
        target = next((x for x in m if x.group(1) == base), m[0] if m else None)
        if not target:
            raise SystemExit(f'override: struct nao encontrada em {os.path.basename(path)}')
        add = ''.join(f'\n    {f}' for f in edits['struct_fields'] if f not in txt)
        txt = txt[:target.start()] + add + txt[target.start():]
    if edits.get('append'):
        add = ''.join(a + '\n' for a in edits['append'] if a not in txt)
        j = txt.rfind('#endif')
        txt = (txt[:j] + add + txt[j:]) if j >= 0 else txt + add
    if txt != orig:
        write(path, txt)
        return True
    return False


def apply(out_dir, odir=DEFAULT_DIR):
    n = 0
    if not os.path.isdir(odir):
        return 0
    for name in sorted(os.listdir(odir)):
        sub = os.path.join(odir, name)
        if not os.path.isdir(sub):
            continue
        target = os.path.join(out_dir, name)
        if not os.path.exists(target):
            raise SystemExit(f'override para arquivo inexistente: {name}')
        if apply_file(target, sub):
            n += 1
    return n


# ------------------------------------------------------------------ extract (migracao)
def _preceding_comment(raw_text):
    """Linhas de comentario contiguas no fim de um pedaco 'raw' (cabecalho manual da funcao)."""
    lines = raw_text.splitlines(keepends=True)
    out = []
    while lines:
        s = lines[-1].strip()
        if s and (s.startswith('/*') or s.startswith('*') or s.endswith('*/')) and not STATUS.match(s):
            out.insert(0, lines.pop())
        else:
            break
    return ''.join(out)


def extract(port_dir, regen_dir, tsv, odir=DEFAULT_DIR):
    rows = [l.rstrip('\n').split('\t') for l in open(tsv, encoding='utf-8') if l.strip()]
    keep = {(f, n) for f, n, d, *_ in rows if d in ('manual', 'extra', 'regen?')}
    files = sorted({f for f, _ in keep})
    for f in files:
        pp, pi = split_functions(read(os.path.join(port_dir, f)))
        for (ff, name) in sorted(keep):
            if ff != f:
                continue
            k = pi[name]
            body = pp[k][2]
            if k > 0 and pp[k - 1][0] == 'raw':
                body = _preceding_comment(pp[k - 1][2]) + body
            write(os.path.join(odir, f, 'functions', name + '.c'), body)
    return len(keep)


# ------------------------------------------------------------------ check
def normalize(t):
    return [l.rstrip() for l in t.splitlines() if l.strip() and not STATUS.match(l.strip())]


def check(gen_dir, port_dir, show=8):
    bad = 0
    for f in sorted(os.listdir(port_dir)):
        if not f.endswith(('.c', '.h')):
            continue
        g = os.path.join(gen_dir, f)
        if not os.path.exists(g):
            print(f'so na PORT_C: {f}')
            bad += 1
            continue
        a, b = normalize(read(os.path.join(port_dir, f))), normalize(read(g))
        if a != b:
            bad += 1
            d = [l for l in difflib.unified_diff(b, a, 'gerado', 'PORT_C', n=0, lineterm='') if not l.startswith(('---', '+++', '@@'))]
            print(f'##### {f} ({len(d)} linhas)')
            print('\n'.join(d[:show]))
    print(f'arquivos com diferenca: {bad}')
    return bad


def main():
    a = sys.argv[1:]
    odir = a[a.index('--overrides') + 1] if '--overrides' in a else DEFAULT_DIR
    if not a:
        print(__doc__)
        return 2
    if a[0] == 'apply':
        print(f'overrides aplicados em {apply(a[1], odir)} arquivos')
    elif a[0] == 'extract':
        print(f'funcoes extraidas: {extract(a[1], a[2], a[3], odir)}')
    elif a[0] == 'check':
        return 1 if check(a[1], a[2], int(a[a.index('--show') + 1]) if '--show' in a else 8) else 0
    return 0


if __name__ == '__main__':
    sys.exit(main())
