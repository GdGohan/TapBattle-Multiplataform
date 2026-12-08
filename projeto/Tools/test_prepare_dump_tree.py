#!/usr/bin/env python3
"""Regressão: base e mods com Dump viram PACs antes dos perfis de assets."""
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import pac_tool
import prepare_dump_tree as prep
import tcb_char
import tcb_convert_assets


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


def stale_pac():
    # Conteúdo que não deve prevalecer sobre o Dump de mesmo nome.
    return tcb_char.write_pac([(b'bin\0', b'BIN_CNV_ {$info: stale text')])


def read_bin(path):
    entries = tcb_char.read_pac(Path(path).read_bytes())
    return next(data for tag, data in entries if tag.rstrip(b'\0') == b'bin')


def assert_compiled_char(path):
    data = read_bin(path)
    assert data[:8] != b'BIN_CNV_', data[:16]
    rows = tcb_char.read_table(data, 4)
    assert len(rows) == 12 and all(row == [0, 0, 0] for row in rows), rows


def main():
    jar = pac_tool.find_jar()
    if not jar:
        raise SystemExit('PacTool.jar ausente; rode Tools/pac_tool/build.py primeiro')
    with tempfile.TemporaryDirectory(prefix='tcb-dump-profiles-test-') as tmp:
        root = Path(tmp) / 'in'
        out = Path(tmp) / 'prepared'
        (root / 'Dump/gamedata').mkdir(parents=True)
        (root / 'Dump/gamedata/000.bin.txt').write_text(bin_text(), encoding='utf-8')
        (root / 'gamedata.pac').write_bytes(stale_pac())
        (root / 'font.ttf').write_bytes(b'font')

        for mod in ('mod-lowmem', 'mod-web'):
            assets = root / 'Mods' / mod / 'assets'
            (assets / 'Dump/char00').mkdir(parents=True)
            (assets / 'Dump/char00/000.bin.txt').write_text(bin_text(), encoding='utf-8')
            (assets / 'char00.pac').write_bytes(stale_pac())
            (assets.parent / 'mod.ini').write_text('[mod]\nname=' + mod + '\n', encoding='utf-8')

        # ZIPs também podem pôr Dump/ diretamente na raiz do mod, sem assets/.
        bare_mod = root / 'Mods' / 'mod-root-dump'
        (bare_mod / 'Dump/char00').mkdir(parents=True)
        (bare_mod / 'Dump/char00/000.bin.txt').write_text(bin_text(), encoding='utf-8')
        (bare_mod / 'mod.ini').write_text('[mod]\nname=root\n', encoding='utf-8')

        prep.prepare_tree(str(root), str(out), jar)
        assert not any(p.name.lower() == 'dump' for p in out.rglob('*') if p.is_dir())
        assert (out / 'font.ttf').read_bytes() == b'font'
        assert (out / 'Mods/mod-lowmem/mod.ini').is_file()
        assert_compiled_char(out / 'Mods/mod-lowmem/assets/char00.pac')
        assert_compiled_char(out / 'Mods/mod-web/assets/char00.pac')
        assert (out / 'Mods/mod-root-dump/mod.ini').is_file()
        assert_compiled_char(out / 'Mods/mod-root-dump/assets/char00.pac')
        assert_compiled_char(out / 'gamedata.pac')

        # Sem PAC-base pronto, o perfil ainda recebe o gamedata compilado do Dump.
        (root / 'gamedata.pac').unlink()
        dump_only = Path(tmp) / 'prepared-dump-only'
        prep.prepare_tree(str(root), str(dump_only), jar)
        assert_compiled_char(dump_only / 'gamedata.pac')

        # Repete o mesmo fluxo de conversão usado pelos perfis de CI.
        for profile in ('lowmem', 'web'):
            converted = Path(tmp) / ('out-' + profile)
            subprocess.run([
                sys.executable, str(HERE / 'tcb_convert_assets.py'), str(out), str(converted),
                '--profile', profile, '--jobs', '1'
            ], check=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            assert_compiled_char(converted / 'Mods/mod-lowmem/assets/char00.pac')
            assert_compiled_char(converted / 'Mods/mod-web/assets/char00.pac')
            assert_compiled_char(converted / 'Mods/mod-root-dump/assets/char00.pac')
            assert not any(p.name.lower() == 'dump' for p in converted.rglob('*') if p.is_dir())

        try:
            tcb_char.read_table(b'BIN_CNV_ {$COUNT: 5, $HDAT_4:{$info:', 4)
        except ValueError as exc:
            assert 'texto Dump' in str(exc)
        else:
            raise AssertionError('BIN textual não foi rejeitado com diagnóstico')
        bad_hdat = bytearray(38)
        bad_hdat[34:38] = b'$inf'
        try:
            tcb_char.read_table(bytes(bad_hdat), 4)
        except ValueError as exc:
            assert '$info' in str(exc)
        else:
            raise AssertionError('marcador $info no HDAT 4 não foi detectado')

    print('test_prepare_dump_tree: ok')
    return 0


if __name__ == '__main__':
    sys.exit(main())
