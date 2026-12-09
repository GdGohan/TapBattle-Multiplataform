#!/usr/bin/env python3
"""Prepara assets de mods para os montadores JavaME.

Aceita:
  Mods/<id>/assets/Dump/<nome-do-pac>/<arquivos do modo Dump do jogo>
  Mods/<id>/Dump/<nome-do-pac>/<arquivos do modo Dump do jogo>
e também PACs já reconstruídos em assets/. O Dump compilado substitui um PAC
temporário ou vazio com o mesmo nome.

O Dump do jogo é TEXTO-FONTE: .bin.txt / .cnv.txt / .dac.txt (e .bin.txt
dentro de cada pasta .spr), que o PacBuilder do jogo compila para binário
antes de empacotar. Quem compila aqui é o PacTool.jar (java/builder +
java/extractor sem Android, gerado por projeto/Tools/pac_tool/build.py) — a
mesma lógica do jogo/app, inclusive o caso especial do gamedata.pac (o
"dac" dele é um BIN) e do text00.pac.

Sem o jar, só dá para tratar Dump que já esteja binário (png/bin/cnv/dac/...);
com texto-fonte o script para com uma mensagem dizendo como compilar o jar.

Uso:
    python preparar_dump.py --assets-root Mods --output-root build-mods [--pac-tool PacTool.jar] [--report relatorio.txt]

O resultado fica em build-mods/<mod>/ com os .pac prontos, para passar ao
montador com --mod-assets.

Saída: 0 ok; 1 se algum mod falhou (o erro fica no relatório); 2 erro geral.
"""
import argparse
import os
import shutil
import sys
import tempfile
from pathlib import Path

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.abspath(os.path.join(HERE, '..', '..', 'Tools')))
import pac_tool


def copy_plain(assets, out_dir):
    """Copia os arquivos normais do mod (Config, .ogg, .pac já prontos...)."""
    for item in sorted(assets.iterdir()):
        if item.name.lower() == 'dump':
            continue
        target = out_dir / item.name
        if item.is_dir():
            shutil.copytree(str(item), str(target), dirs_exist_ok=True)
        elif item.is_file():
            shutil.copy2(str(item), str(target))


def find_dump(parent):
    for name in ('Dump', 'dump'):
        path = parent / name
        if path.is_dir():
            return path
    return None


def prepare_one(mod_dir, out_dir, jar, log, base_assets=''):
    assets = mod_dir / 'assets'
    if not assets.is_dir():
        # Algumas distribuições já colocam o conteúdo diretamente em Mods/<id>.
        assets = mod_dir
    out_dir.mkdir(parents=True, exist_ok=True)
    copy_plain(assets, out_dir)

    # ZIPs de mods usam tanto assets/Dump quanto Dump ao lado de assets.
    # O segundo formato costuma vir com PACs temporários dentro de assets/.
    dump_dirs = []
    for parent in dict.fromkeys((assets, mod_dir)):
        dump = find_dump(parent)
        if dump is not None and dump not in dump_dirs:
            dump_dirs.append(dump)
    if not dump_dirs:
        return 0

    made = {}

    def keep_pac(name, data):
        pac_name = name[:-4] if name.lower().endswith('.pac') else name
        filename = pac_name + '.pac'
        if filename.lower() in made:
            raise RuntimeError('Dois Dumps geraram o mesmo PAC: ' + filename)
        existing = [p for p in out_dir.iterdir() if p.name.lower() == filename.lower()]
        if existing:
            # O jogo, quando a pasta Dump existe, compila e carrega ela e ignora
            # o .pac: aqui vale a mesma regra (o Dump vence), mas avisa.
            print('  %s: o Dump substitui o .pac que veio em assets/' % filename)
            for path in existing:
                if path.is_dir():
                    shutil.rmtree(str(path))
                else:
                    path.unlink()
        dest = out_dir / filename
        dest.write_bytes(data)
        made[filename.lower()] = dest

    with tempfile.TemporaryDirectory() as work:
        for i, dump in enumerate(dump_dirs):
            tmp = Path(work) / str(i)
            tmp.mkdir()
            if jar:
                pac_tool.build_all(str(dump), str(tmp), jar, base_assets)
            elif pac_tool.has_text_sources(str(dump)):
                raise RuntimeError(
                    'Dump com fonte textual e sem PacTool.jar: compile com '
                    '"python projeto/Tools/pac_tool/build.py" e passe --pac-tool')
            else:
                # Sem o jar: só Dump já binário (sem .bin.txt/.cnv.txt/.dac.txt).
                pac_tool.pack_dump_fallback(str(dump), str(tmp))
            for f in sorted(os.listdir(tmp)):
                if f.lower().endswith('.pac'):
                    keep_pac(f, (tmp / f).read_bytes())

    log.append('  ' + ', '.join(sorted(made)))
    return len(made)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--assets-root', required=True)
    ap.add_argument('--output-root', required=True)
    ap.add_argument('--pac-tool', default='',
                    help='caminho do PacTool.jar (padrao: $PAC_TOOL ou o build do repositorio)')
    ap.add_argument('--base-assets', default='',
                    help='assets do jogo base, que completam o Dump incompleto do mod '
                         '(padrao: a pasta pai de --assets-root, ou seja assets/ quando for assets/Mods)')
    ap.add_argument('--report', default='')
    a = ap.parse_args()

    root, output = Path(a.assets_root), Path(a.output_root)
    base_assets = a.base_assets or str(root.resolve().parent)
    if not root.is_dir():
        ap.error('pasta Mods nao encontrada: ' + str(root))
    jar = pac_tool.find_jar(a.pac_tool)
    if not jar and pac_tool.has_text_sources(str(root)):
        print('AVISO: PacTool.jar nao encontrado; Dump com texto nao compila '
              '(python projeto/Tools/pac_tool/build.py)', file=sys.stderr)

    shutil.rmtree(str(output), ignore_errors=True)
    output.mkdir(parents=True)
    report, count, failed, seen = [], 0, False, 0
    for mod in sorted(root.iterdir(), key=lambda p: p.name.lower()):
        if not mod.is_dir():
            continue
        # A pasta base não é um mod instalável e já está no pacote de assets.
        if mod.name.lower() == 'base':
            continue
        seen += 1
        target = output / mod.name
        lines = []
        try:
            made = prepare_one(mod, target, jar, lines, base_assets)
        except Exception as exc:
            print('ERRO no mod %s: %s' % (mod.name, exc), file=sys.stderr)
            shutil.rmtree(str(target), ignore_errors=True)
            report.append('%s: ERRO (%s)' % (mod.name, exc))
            failed = True
            continue
        if not target.is_dir() or not any(target.iterdir()):
            shutil.rmtree(str(target), ignore_errors=True)
            continue
        report.append('{}: {} PAC(s)'.format(mod.name, made))
        report += lines
        count += 1
    if not seen:
        report.append('Nenhum mod encontrado em ' + str(root))
    content = '\n'.join(report) + '\n'
    print(content, end='')
    if a.report:
        Path(a.report).write_text(content, encoding='utf-8')
    if failed:
        sys.exit(1)


if __name__ == '__main__':
    try:
        main()
    except Exception as exc:
        print('ERRO ao preparar Dump JavaME: ' + str(exc), file=sys.stderr)
        sys.exit(2)
