#!/usr/bin/env python3
"""Regressão para mods JavaME com PAC-placeholder e Dump dentro/fora de assets/."""
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent / 'platforms' / 'javame'))
import pac_tool
import tcb_char
import preparar_dump


def bin_text():
    out = ['BIN_CNV_ {$COUNT: 5,']
    for i in range(5):
        cols, rows = (3, 12) if i == 4 else (1, 1)
        size = cols * rows * 2
        out.append('   $HDAT_%d:{$info:{$COL: %d, $ROW: %d, $SZ: &%08X},' % (i, cols, rows, size))
        out.append('      $RAW:B[')
        out.append('         ' + ' '.join('&00,' for _ in range(size)))
        out.append('      ],')
        out.append('   },')
    out.append('}')
    return '\n'.join(out) + '\n'


def placeholder_pac():
    return tcb_char.write_pac([(b'bin\0', b'BIN_CNV_ {$COUNT: 0, placeholder')])


def verify_compiled(path):
    entries = tcb_char.read_pac(path.read_bytes())
    data = next(data for tag, data in entries if tag.rstrip(b'\0') == b'bin')
    assert not data.startswith(b'BIN_CNV_'), 'o PAC placeholder/textual prevaleceu sobre o Dump'
    rows = tcb_char.read_table(data, 4)
    assert len(rows) == 12 and all(row == [0, 0, 0] for row in rows), rows


def main():
    jar = pac_tool.find_jar()
    if not jar:
        raise SystemExit('PacTool.jar ausente; rode Tools/pac_tool/build.py primeiro')
    with tempfile.TemporaryDirectory(prefix='tcb-javame-dump-test-') as tmp:
        root = Path(tmp)
        layouts = (
            ('root-dump', 'root', '000.bin.txt'),
            ('assets-dump', 'assets', '000.bin.txt'),
            ('assets-dump-bin-text', 'assets', '000.bin'),
        )
        for name, layout, source_name in layouts:
            mod = root / name
            assets = mod / 'assets'
            assets.mkdir(parents=True)
            (assets / 'Char00.PAC').write_bytes(placeholder_pac())
            dump_parent = mod if layout == 'root' else assets
            dump = dump_parent / 'Dump' / 'char00'
            dump.mkdir(parents=True)
            (dump / source_name).write_text(bin_text(), encoding='utf-8')
            assert pac_tool.has_text_sources(str(dump))
            out = root / ('out-' + name)
            logs = []
            made = preparar_dump.prepare_one(mod, out, jar, logs)
            assert made == 1, (layout, made, logs)
            assert (out / 'char00.pac').is_file()
            assert not (out / 'Char00.PAC').exists(), 'PAC-placeholder duplicado por diferença de caixa'
            verify_compiled(out / 'char00.pac')
    print('test_javame_prepare_dump: ok (Dump raiz/assets, .bin textual normalizado e PAC-placeholder substituído)')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
