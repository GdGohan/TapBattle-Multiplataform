#!/usr/bin/env python3
"""Separa os overrides em uma funcao por arquivo (uso unico, de manutencao).

O apply substitui a funcao de mesmo nome que o arquivo de override tem no nome. Quando o arquivo
trazia mais de uma funcao (um auxiliar `static` junto do alvo), cada aplicacao reescrevia o alvo
com o auxiliar junto e o auxiliar que ja estava no arquivo virava uma segunda definicao - foi o que
duplicou MenuKit.c (mk_grad), WifiSearch.c (wifi_finish, wifi_btn_click) e Stereo.c.

Aqui cada auxiliar passa a ter o proprio arquivo (entra uma vez, como qualquer auxiliar de override)
e as linhas que nao sao funcao (extern, includes) vao para o "prelude" do edits.json.
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from c_funcs import split_functions  # noqa: E402

OVR = os.path.join(HERE, 'overrides')


def main():
    moved = 0
    for d in sorted(os.listdir(OVR)):
        fdir = os.path.join(OVR, d, 'functions')
        if not os.path.isdir(fdir):
            continue
        edits_p = os.path.join(OVR, d, 'edits.json')
        edits = json.loads(open(edits_p, encoding='utf-8').read()) if os.path.exists(edits_p) else {}
        prelude = edits.get('prelude', '')
        changed = False
        for f in sorted(os.listdir(fdir)):
            if not f.endswith('.c'):
                continue
            target = f[:-2]
            path = os.path.join(fdir, f)
            txt = open(path, encoding='utf-8').read()
            pieces, index = split_functions(txt)
            fns = [p for p in pieces if p[0] == 'fn']
            if len(fns) <= 1:
                continue
            keep = None
            for p in fns:
                if p[1] == target:
                    keep = p
            if keep is None:
                print(f'  {d}/{f}: nenhuma funcao {target}; deixado como esta')
                continue
            # Linhas fora de funcao (extern/includes) que estavam antes do alvo vao para o prelude.
            head = ''.join(p[2] for p in pieces if p[0] == 'raw')
            code = [l for l in head.splitlines() if l.strip() and not l.strip().startswith(('/*', '*', '//'))]
            comments = [l for l in head.splitlines() if l.strip().startswith(('/*', '*', '//'))]
            for l in code:
                if l.strip() not in prelude:
                    prelude += l.rstrip('\n') + '\n'
            body = ('\n'.join(comments) + '\n' if comments else '') + keep[2]
            open(path, 'w', encoding='utf-8', newline='\n').write(body)
            for p in fns:
                if p is keep:
                    continue
                out = os.path.join(fdir, p[1] + '.c')
                if os.path.exists(out):
                    if open(out, encoding='utf-8').read() != p[2]:
                        print(f'  !! {d}: {p[1]} ja existe com outro texto')
                    continue
                open(out, 'w', encoding='utf-8', newline='\n').write(p[2])
                moved += 1
                print(f'  {d}/{f}: {p[1]} -> {p[1]}.c')
            changed = True
        if changed and prelude.strip() and prelude != edits.get('prelude', ''):
            edits['prelude'] = prelude
            open(edits_p, 'w', encoding='utf-8', newline='\n').write(json.dumps(edits, indent=1, ensure_ascii=False) + '\n')
            print(f'  {d}/edits.json: prelude atualizado')
    print(f'funcoes movidas: {moved}')


if __name__ == '__main__':
    main()
