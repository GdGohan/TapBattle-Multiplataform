#!/usr/bin/env python3
"""Compila Dump/ de assets-base e Mods/<id>/assets para PACs antes dos perfis.

Uso:
  python prepare_dump_tree.py ASSETS_IN ASSETS_OUT [--pac-tool PacTool.jar]

A saída mantém os assets normais, remove as pastas Dump/ já compiladas e
sobrepõe os .pac gerados aos .pac de mesmo nome. Isso permite que o conversor
psp/lowmem/web (e qualquer empacotador que consuma seu resultado) trate mods
que distribuem fontes do modo Dump em vez de PACs prontos.
"""
import argparse
import os
import shutil
import sys
import tempfile
from pathlib import Path

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import pac_tool


def _link_or_copy(src, dst):
    try:
        os.link(src, dst)
    except OSError:
        shutil.copy2(src, dst)


def _is_dump(name):
    return name.lower() == 'dump'


def _ignore_dump_dirs(directory, names):
    return [name for name in names
            if _is_dump(name) and os.path.isdir(os.path.join(directory, name))]


def _find_dumps(root):
    found = []
    for current, dirs, _ in os.walk(root):
        dirs.sort(key=str.lower)
        dumps = [name for name in dirs if _is_dump(name)]
        for name in dumps:
            found.append(Path(current) / name)
            dirs.remove(name)  # o PacTool compila o Dump inteiro como uma unidade
    return found


def _remove_casefold_match(folder, filename):
    wanted = filename.lower()
    for name in os.listdir(folder):
        if name.lower() != wanted:
            continue
        path = os.path.join(folder, name)
        if os.path.isdir(path) and not os.path.islink(path):
            shutil.rmtree(path)
        else:
            os.unlink(path)


def _compile_dump(dump, target, jar):
    pack_dirs = [p for p in dump.iterdir() if p.is_dir()
                 and p.name.lower() not in ('#help', '_backup_formato_antigo')
                 and not p.name.lower().endswith('.spr')]
    if not pack_dirs:
        if any(dump.iterdir()):
            raise ValueError('Dump sem subpastas de packs; esperado Dump/<nome-do-pack>/...: ' + str(dump))
        print('[dump] vazio, ignorado:', dump)
        return 0

    with tempfile.TemporaryDirectory(prefix='tcb-dump-tree-') as tmp:
        if jar:
            pac_tool.build_all(str(dump), tmp, jar)
        elif pac_tool.has_text_sources(str(dump)):
            raise pac_tool.PacToolError(
                'Dump contém fontes textuais e PacTool.jar não foi encontrado; compile-o antes da conversão')
        else:
            pac_tool.pack_dump_fallback(str(dump), tmp)
        generated = sorted(Path(tmp).glob('*.pac'), key=lambda p: p.name.lower())
        if not generated:
            raise ValueError('PacTool não gerou nenhum .pac para ' + str(dump))
        os.makedirs(target, exist_ok=True)
        for pac in generated:
            _remove_casefold_match(target, pac.name)
            shutil.copy2(pac, os.path.join(target, pac.name))
            print('[dump] compilado:', os.path.relpath(pac, tmp), '->', target)
        return len(generated)


def prepare_tree(source, output, jar=''):
    source, output = os.path.abspath(source), os.path.abspath(output)
    if not os.path.isdir(source):
        raise FileNotFoundError('pasta de assets não encontrada: ' + source)
    common = os.path.commonpath((source, output))
    if source == output or common in (source, output):
        raise ValueError('ASSETS_OUT deve ficar fora de ASSETS_IN')
    tool = pac_tool.find_jar(jar)
    dumps = _find_dumps(source)
    if dumps and not tool and any(pac_tool.has_text_sources(str(p)) for p in dumps):
        raise pac_tool.PacToolError('PacTool.jar é necessário para compilar Dump textual')

    shutil.rmtree(output, ignore_errors=True)
    shutil.copytree(source, output, copy_function=_link_or_copy,
                    ignore=_ignore_dump_dirs)
    made = 0
    for dump in dumps:
        rel_parent = os.path.relpath(str(dump.parent), source)
        rel_parts = Path(rel_parent).parts if rel_parent != '.' else ()
        # Alguns ZIPs distribuem Mods/<id>/Dump diretamente na raiz do mod,
        # enquanto o runtime e os perfis de assets esperam Mods/<id>/assets/.
        if len(rel_parts) >= 2 and rel_parts[-2].lower() == 'mods' and rel_parts[-1].lower() != 'assets':
            rel_parent = os.path.join(rel_parent, 'assets')
        target = output if rel_parent == '.' else os.path.join(output, rel_parent)
        made += _compile_dump(dump, target, tool)
    print('[dump] %d PAC(s) compilado(s) em %s; fontes Dump removidas da vista' % (made, output))
    return made


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('assets_in')
    ap.add_argument('assets_out')
    ap.add_argument('--pac-tool', default='', help='PacTool.jar (padrão: $PAC_TOOL ou build do repositório)')
    args = ap.parse_args(argv)
    try:
        prepare_tree(args.assets_in, args.assets_out, args.pac_tool)
        return 0
    except Exception as exc:
        print('ERRO ao preparar Dump dos assets: ' + str(exc), file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
