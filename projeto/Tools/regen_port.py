#!/usr/bin/env python3
"""Fluxo reproduzivel JAVA -> j2c.py -> PORT_C (passo 13.6/13.8 do plano).

    regen_port.py [--out DIR] [--java DIR] [--no-backup]

Etapas, sempre nesta ordem:
  1. j2c.py traduz java/ para DIR (indexando a camada android_psp_compat e PORT_C/include);
  2. copia o runtime (Tools/templates: j2c_runtime.h, j2c_memory.*, j2c_sjis.c) e PORT_C/include;
  3. patch_psp_network.py (adaptador TCP do PSP para as AsyncTask de rede);
  4. port_overrides.py apply (adaptacoes explicitas por funcao em Tools/overrides/);
  5. censo de J2C_TODO.

Sem --out, gera em PORT_C depois de guardar a versao anterior em PORT_C.bak-<data> (a menos de --no-backup).
"""
import datetime
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)                      # .../projeto
PSP = os.path.dirname(ROOT)                       # .../psp
COMPAT_INC = os.path.join(ROOT, 'PSP', 'android_psp_compat', 'include')


def run(args):
    print('$', ' '.join(os.path.basename(a) if i < 2 else a for i, a in enumerate(args)))
    r = subprocess.run(args)
    if r.returncode:
        raise SystemExit(f'falhou ({r.returncode}): {args[1]}')


def main():
    a = sys.argv[1:]
    java = a[a.index('--java') + 1] if '--java' in a else os.path.join(PSP, 'java')
    if '--sem-compat' not in a and not os.path.isdir(COMPAT_INC):
        raise SystemExit(
            'regen_port: falta a camada de headers ' + COMPAT_INC + '.\n'
            '  Sem ela o tradutor não indexa constantes e APIs Android/GL: o resultado vira J2C_TODO\n'
            '  em massa e a PORT_C não pode ser comparada. Inclua projeto/PSP/android_psp_compat/include\n'
            '  no checkout, ou rode com --sem-compat só para diagnóstico (não copie o resultado para PORT_C).')
    port = os.path.join(ROOT, 'PORT_C')
    out = os.path.abspath(a[a.index('--out') + 1]) if '--out' in a else port
    py = sys.executable
    include_src = os.path.join(port, 'include')
    if out == port and '--full' not in a:
        # Incremental: gera numa pasta temporaria e so copia para a PORT_C os arquivos que mudaram
        # (os outros mantem a data, entao o make recompila so o necessario).
        tmp = port + '.regen-tmp'
        if os.path.exists(tmp):
            shutil.rmtree(tmp)
        os.makedirs(tmp)
        shutil.copytree(os.path.join(port, 'include'), os.path.join(tmp, 'include'))
        r = subprocess.run([py, os.path.abspath(__file__), '--out', tmp] + (['--java', java] if '--java' in a else []) + (['--sem-compat'] if '--sem-compat' in a else []))
        if r.returncode:
            raise SystemExit(r.returncode)
        if '--no-backup' not in a:
            bak = port + '.bak-' + datetime.datetime.now().strftime('%Y%m%d-%H%M%S')
            shutil.copytree(port, bak)
            print(f'backup: {bak}')
        changed = removed = 0
        new_files = {f for f in os.listdir(tmp) if os.path.isfile(os.path.join(tmp, f))}
        for f in sorted(new_files):
            src, dst = os.path.join(tmp, f), os.path.join(port, f)
            with open(src, 'rb') as fa:
                data = fa.read()
            old = None
            if os.path.exists(dst):
                with open(dst, 'rb') as fb:
                    old = fb.read()
            if old != data:
                with open(dst, 'wb') as fb:
                    fb.write(data)
                changed += 1
        for f in os.listdir(port):
            p = os.path.join(port, f)
            if os.path.isfile(p) and f.endswith(('.c', '.h')) and f not in new_files:
                os.remove(p)
                removed += 1
        shutil.rmtree(tmp)
        print(f'PORT_C: {changed} arquivos alterados, {removed} removidos (o resto ficou intacto)')
        return
    if out == port:
        if '--no-backup' not in a:
            bak = port + '.bak-' + datetime.datetime.now().strftime('%Y%m%d-%H%M%S')
            shutil.copytree(port, bak)
            print(f'backup: {bak}')
        include_src = os.path.join(port + '.inc-tmp')
        if os.path.exists(include_src):
            shutil.rmtree(include_src)
        shutil.copytree(os.path.join(port, 'include'), include_src)
        for f in os.listdir(port):
            p = os.path.join(port, f)
            if os.path.isfile(p) and f.endswith(('.c', '.h', '.txt')):
                os.remove(p)
    os.makedirs(out, exist_ok=True)
    if include_src != os.path.join(out, 'include'):
        dst = os.path.join(out, 'include')
        if os.path.exists(dst):
            shutil.rmtree(dst)
        shutil.copytree(include_src, dst)
    if include_src.endswith('.inc-tmp'):
        shutil.rmtree(include_src)
    compat = os.pathsep.join([COMPAT_INC, os.path.join(out, 'include')])
    run([py, os.path.join(HERE, 'j2c.py'), java, out, '--compat', compat])
    for f in sorted(os.listdir(os.path.join(HERE, 'templates'))):
        shutil.copy2(os.path.join(HERE, 'templates', f), os.path.join(out, f))
    run([py, os.path.join(HERE, 'patch_psp_network.py'), out])
    run([py, os.path.join(HERE, 'port_overrides.py'), 'apply', out])
    run([py, os.path.join(HERE, 'todo_census.py'), out, '--top', '0', '--json', os.path.join(out, 'j2c_todo.json')])


if __name__ == '__main__':
    main()
