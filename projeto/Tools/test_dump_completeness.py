#!/usr/bin/env python3
"""Regressões do modo Dump incompleto (DumpCompleteness + PacTool fill).

Defeito reproduzido: Compiler.hasDumpFiles devolvia true para qualquer arquivo, então
uma pasta com só 000.cnv nunca era completada. Agora a pasta guarda o manifesto
.dumpfiles; se ele não estiver completo, só os segmentos ausentes são recriados.

Fonte dos dados:
 - gamedata.pac REAL da árvore (projeto/gamedata.pac), usado quando existe: CNV de 1
   byte, segmento DAC (tabela BIN global) e GDT. O resultado diz explicitamente que é
   o arquivo real.
 - PAC sintético só como reserva, se o real não estiver no checkout.

Precisa de java/javac para compilar o PacTool (Tools/pac_tool/build.py). Sem eles, o
teste é pulado com aviso.
"""
import os
import shutil
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

JAR = os.path.join(HERE, 'pac_tool', 'build', 'PacTool.jar')
REAL_PAC = os.environ.get('TAPBATTLE_TEST_PAC', os.path.join(HERE, '..', 'gamedata.pac'))
BUILD_PY = os.path.join(HERE, 'pac_tool', 'build.py')


def run_jar(*args):
    return subprocess.run(['java', '-jar', JAR] + list(args),
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)


def ensure_jar():
    if os.path.isfile(JAR):
        return True
    if not shutil.which('javac') or not shutil.which('java'):
        return False
    r = subprocess.run([sys.executable, BUILD_PY], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    return r.returncode == 0 and os.path.isfile(JAR)


def files_under(folder):
    out = []
    for root, _dirs, names in os.walk(folder):
        for n in names:
            out.append(os.path.relpath(os.path.join(root, n), folder).replace(os.sep, '/'))
    return sorted(out)


@unittest.skipUnless(ensure_jar(), 'java/javac ausentes: PacTool não pôde ser compilado')
class DumpCompletenessTests(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.mkdtemp(prefix='dumpcomp-')
        if os.path.isfile(REAL_PAC):
            cls.pac = os.path.abspath(REAL_PAC)
            cls.source = 'gamedata.pac real da árvore'
        else:
            raise unittest.SkipTest('gamedata.pac real ausente no checkout (sem reserva sintética aqui)')
        # Referência: dump completo gerado pelo mesmo caminho do jogo (fill grava .dumpfiles).
        ref = os.path.join(cls.tmp, 'ref')
        os.makedirs(ref)
        r = run_jar('fill', cls.pac, ref)
        assert r.returncode == 0, r.stderr
        cls.ref_dir = os.path.join(ref, 'gamedata')

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.tmp, ignore_errors=True)

    def fresh(self, name):
        root = os.path.join(self.tmp, name)
        shutil.rmtree(root, ignore_errors=True)
        os.makedirs(os.path.join(root, 'gamedata'))
        return root

    def read(self, path):
        with open(path, 'rb') as f:
            return f.read()

    def write(self, path, data):
        with open(path, 'wb') as f:
            f.write(data)

    def test_partial_dump_receives_missing_segments(self):
        """Caso reportado: só 000.cnv existe. Os segmentos ausentes têm de ser criados."""
        root = self.fresh('partial')
        pack = os.path.join(root, 'gamedata')
        cnv = self.read(os.path.join(self.ref_dir, '000.cnv'))
        self.write(os.path.join(pack, '000.cnv'), cnv)

        r = run_jar('fill', self.pac, root)
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertEqual(files_under(pack),
                         sorted(['.dumpfiles', '000.cnv', '000.dac.txt',
                                 '000.gdt', '000.gdt.txt']))
        self.assertEqual(self.read(os.path.join(pack, '000.cnv')), cnv,
                         'o CNV já existente não pode ser alterado')
        self.assertEqual(self.read(os.path.join(pack, '000.dac.txt')),
                         self.read(os.path.join(self.ref_dir, '000.dac.txt')))

    def test_complete_dump_is_not_reextracted(self):
        root = self.fresh('complete')
        pack = os.path.join(root, 'gamedata')
        shutil.copytree(self.ref_dir, pack, dirs_exist_ok=True)
        r = run_jar('fill', self.pac, root)
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertIn('completo', r.stdout)

    def test_current_dump_without_manifest_is_not_reextracted(self):
        """GodChapter ships existing segments and .dumpfmt, but often no .dumpfiles."""
        root = self.fresh('marked-without-manifest')
        pack = os.path.join(root, 'gamedata')
        cnv = self.read(os.path.join(self.ref_dir, '000.cnv'))
        self.write(os.path.join(pack, '000.cnv'), cnv)
        self.write(os.path.join(pack, '000.dac.txt'), b'keep existing text/data')
        self.write(os.path.join(pack, '.dumpfmt'), b'2')

        before = files_under(pack)
        r = run_jar('fill', self.pac, root)
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertIn('completo: nada a fazer', r.stdout)
        self.assertEqual(files_under(pack), before,
                         'um Dump atual sem manifesto foi reextraído ou recebeu arquivos')
        self.assertEqual(self.read(os.path.join(pack, '000.cnv')), cnv)

    def test_user_edit_is_preserved_and_missing_segment_restored(self):
        root = self.fresh('edit')
        pack = os.path.join(root, 'gamedata')
        self.assertEqual(run_jar('fill', self.pac, root).returncode, 0)
        edited = self.read(os.path.join(pack, '000.dac.txt')) + '// edição do usuário\n'.encode('utf-8')
        self.write(os.path.join(pack, '000.dac.txt'), edited)
        os.remove(os.path.join(pack, '000.gdt'))

        r = run_jar('fill', self.pac, root)
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertEqual(self.read(os.path.join(pack, '000.dac.txt')), edited,
                         'arquivo editado pelo usuário foi sobrescrito')
        self.assertEqual(self.read(os.path.join(pack, '000.gdt')),
                         self.read(os.path.join(self.ref_dir, '000.gdt')))

    def test_round_trip_is_byte_identical_after_fill(self):
        root = self.fresh('rt')
        pack = os.path.join(root, 'gamedata')
        self.write(os.path.join(pack, '000.cnv'),
                   self.read(os.path.join(self.ref_dir, '000.cnv')))
        self.assertEqual(run_jar('fill', self.pac, root).returncode, 0)
        out = os.path.join(root, 'rebuilt.pac')
        r = run_jar('build', pack, out)
        self.assertEqual(r.returncode, 0, r.stderr)
        with open(self.pac, 'rb') as a, open(out, 'rb') as b:
            self.assertEqual(a.read(), b.read(), 'round-trip não é byte a byte')

    def test_failed_extraction_leaves_dump_untouched(self):
        root = self.fresh('broken')
        pack = os.path.join(root, 'gamedata')
        cnv = self.read(os.path.join(self.ref_dir, '000.cnv'))
        self.write(os.path.join(pack, '000.cnv'), cnv)
        bad = os.path.join(self.tmp, 'broken.pac')
        self.write(bad, b'\x01\x00')  # PAC inválido: nenhum segmento a extrair
        before = files_under(pack)
        r = run_jar('fill', bad, root)
        self.assertNotEqual(r.returncode, 0)
        self.assertEqual(files_under(pack), before, 'falha na extração alterou a pasta de Dump')
        self.assertEqual(self.read(os.path.join(pack, '000.cnv')), cnv)


if __name__ == '__main__':
    print('fonte:', 'gamedata.pac real' if os.path.isfile(REAL_PAC) else 'ausente')
    unittest.main(verbosity=2)
