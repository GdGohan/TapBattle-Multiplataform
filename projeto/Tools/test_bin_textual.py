#!/usr/bin/env python3
"""Regressões: .bin textual (BIN_CNV_) versus .bin.txt-fonte.

Regra (igual nos dois lados, Java PacBuilder e Tools/pac_tool.py):
 - .bin textual sem .bin.txt ao lado  -> é fonte; compila e gera .bin binário;
 - .bin textual com .bin.txt          -> .bin.txt é a fonte; o .bin textual é descartado;
 - .bin binário (não textual)         -> continua sendo empacotado tal e qual;
 - empacotar sem compilar um .bin textual é erro explícito, nunca segmento inválido.

Fonte dos dados: o DAC global do gamedata.pac REAL da árvore (extraído com o PacTool).
Os originais das pastas de teste nunca são alterados.
"""
import os
import shutil
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import pac_tool as PT  # noqa: E402

JAR = os.path.join(HERE, 'pac_tool', 'build', 'PacTool.jar')
REAL_PAC = os.path.join(HERE, '..', 'gamedata.pac')


def jar_run(*args):
    return subprocess.run(['java', '-jar', JAR] + list(args),
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)


def read(path):
    with open(path, 'rb') as f:
        return f.read()


def write(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as f:
        f.write(data)


def tree(folder):
    out = {}
    for root, _d, names in os.walk(folder):
        for n in names:
            p = os.path.join(root, n)
            out[os.path.relpath(p, folder)] = read(p)
    return out


@unittest.skipUnless(os.path.isfile(JAR) and os.path.isfile(REAL_PAC),
                     'PacTool.jar ou gamedata.pac real ausente')
class TextualBinTests(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.mkdtemp(prefix='bintext-')
        dump = os.path.join(cls.tmp, 'ref')
        os.makedirs(dump)
        r = jar_run('dump', os.path.abspath(REAL_PAC), dump)
        assert r.returncode == 0, r.stderr
        cls.dac_txt = read(os.path.join(dump, 'gamedata', '000.dac.txt'))
        assert cls.dac_txt.lstrip().startswith(b'BIN_CNV_')
        # Referência: a compilação correta vem só do .bin.txt.
        ref = os.path.join(cls.tmp, 'ref_pack')
        write(os.path.join(ref, 'gamedata', '000.bin.txt'), cls.dac_txt)
        cls.ref_pac = os.path.join(cls.tmp, 'ref.pac')
        r = jar_run('build', os.path.join(ref, 'gamedata'), cls.ref_pac)
        assert r.returncode == 0, r.stderr
        cls.ref_bytes = read(cls.ref_pac)

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.tmp, ignore_errors=True)

    def case(self, name, files):
        root = os.path.join(self.tmp, name)
        shutil.rmtree(root, ignore_errors=True)
        for rel, data in files.items():
            write(os.path.join(root, 'Dump', 'gamedata', rel), data)
        return root

    def build(self, root):
        out = os.path.join(root, 'out')
        PT.build_all(os.path.join(root, 'Dump'), out, JAR)
        return read(os.path.join(out, 'gamedata.pac'))

    def test_textual_bin_without_txt_is_compiled_not_packed_raw(self):
        root = self.case('only_bin', {'000.bin': self.dac_txt})
        before = tree(os.path.join(root, 'Dump'))
        pac = self.build(root)
        self.assertEqual(pac, self.ref_bytes, 'o .bin textual deveria compilar como o .bin.txt')
        self.assertEqual(tree(os.path.join(root, 'Dump')), before, 'a árvore de origem foi alterada')

    def test_both_files_use_txt_as_source_without_error(self):
        root = self.case('both', {'000.bin': self.dac_txt, '000.bin.txt': self.dac_txt})
        pac = self.build(root)
        self.assertEqual(pac, self.ref_bytes)
        self.assertEqual(read(os.path.join(root, 'Dump', 'gamedata', '000.bin')), self.dac_txt,
                         'o .bin de origem foi alterado')

    def test_binary_bin_is_packed_as_is(self):
        """Um .bin que NÃO começa com BIN_CNV_ continua sendo empacotado byte a byte."""
        payload = b'\x01\x02\x03\x04\xff\x00BIN'
        root = self.case('binary_only', {'000.bin': payload})
        pac = self.build(root)
        count = int.from_bytes(pac[0:2], 'little')
        self.assertEqual(count, 1)
        offset = int.from_bytes(pac[2:6], 'little')
        size = int.from_bytes(pac[6:10], 'little')
        start = 2 + 16 * count + offset
        self.assertEqual(pac[start:start + size], payload)

    def test_pack_without_compile_rejects_textual_bin(self):
        folder = os.path.join(self.tmp, 'pack_only', 'gamedata')
        write(os.path.join(folder, '000.bin'), self.dac_txt)
        r = jar_run('pack', folder, os.path.join(self.tmp, 'pack_only.pac'))
        self.assertNotEqual(r.returncode, 0, 'pack aceitou .bin textual sem compilar')
        self.assertIn('textual', r.stderr + r.stdout)

    def test_python_fallback_rejects_textual_bin(self):
        folder = os.path.join(self.tmp, 'fallback', 'gamedata')
        write(os.path.join(folder, '000.bin'), self.dac_txt)
        with self.assertRaises(PT.PacToolError):
            PT.pack_folder(folder)

    def test_detection_matches_bom_and_whitespace(self):
        p = os.path.join(self.tmp, 'bom.bin')
        write(p, b'\xef\xbb\xbf  \n' + self.dac_txt)
        self.assertTrue(PT.is_textual_bin(p))
        q = os.path.join(self.tmp, 'bin_real.bin')
        write(q, b'\x00\x01BIN_CNV_')
        self.assertFalse(PT.is_textual_bin(q))


if __name__ == '__main__':
    unittest.main(verbosity=2)
