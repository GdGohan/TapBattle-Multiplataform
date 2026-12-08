#!/usr/bin/env python3
"""Regressões de Tools/prepare_disc_roots.sh (imagens PS2 ISO e Dreamcast CDI por mod).

Fixture SINTÉTICA: um disco de arquivos de texto com base, dois mods com sobreposições
diferentes, um mod sem assets/ e um caso sem mods. Não usa assets reais do jogo.

Verifica:
 - a base não carrega assets/Mods quando há imagens por mod;
 - cada mod recebe a base + SÓ o seu overlay (sem vazar de outro mod);
 - a pasta de origem não é alterada;
 - sem mods, a base é a cópia completa, sem remover nada.
"""
import os
import shutil
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
SCRIPT = os.path.join(HERE, 'prepare_disc_roots.sh')


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)


def tree(folder):
    out = {}
    if not os.path.isdir(folder):
        return out
    for root, _d, names in os.walk(folder):
        for n in names:
            p = os.path.join(root, n)
            with open(p, 'rb') as f:
                out[os.path.relpath(p, folder).replace(os.sep, '/')] = f.read()
    return out


def make_disc(root, with_mods=True):
    write(os.path.join(root, 'SYSTEM.CNF'), 'BOOT2 = cdrom0:\\TCB.ELF;1\n')
    write(os.path.join(root, 'assets', 'a.png'), 'base a')
    write(os.path.join(root, 'assets', 'b.bin'), 'base b')
    write(os.path.join(root, 'assets', 'sub', 'c.txt'), 'base c')
    if with_mods:
        # mod alpha: sobrescreve a.png e acrescenta new.png
        write(os.path.join(root, 'assets', 'Mods', 'alpha', 'assets', 'a.png'), 'alpha a')
        write(os.path.join(root, 'assets', 'Mods', 'alpha', 'assets', 'new.png'), 'alpha new')
        # mod beta: sobrescreve só sub/c.txt
        write(os.path.join(root, 'assets', 'Mods', 'beta', 'assets', 'sub', 'c.txt'), 'beta c')
        # mod gamma: sem assets/ (só metadados) — não gera imagem
        write(os.path.join(root, 'assets', 'Mods', 'gamma', 'mod.ini'), 'name=gamma\n')


class DiscRootsTests(unittest.TestCase):

    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix='discroots-')

    def tearDown(self):
        shutil.rmtree(self.tmp, ignore_errors=True)

    def run_script(self, disc, out):
        r = subprocess.run(['bash', SCRIPT, disc, out], stdout=subprocess.PIPE,
                           stderr=subprocess.PIPE, text=True)
        self.assertEqual(r.returncode, 0, r.stderr)
        return r

    def hash_of(self, mod_id):
        import hashlib
        return hashlib.sha256(mod_id.encode()).hexdigest()[:8]

    def test_base_has_no_mods_and_keeps_base_files(self):
        disc = os.path.join(self.tmp, 'disc')
        make_disc(disc)
        out = os.path.join(self.tmp, 'roots')
        self.run_script(disc, out)
        base = tree(os.path.join(out, 'base'))
        self.assertFalse(any(k.startswith('assets/Mods/') for k in base),
                         'a base carrega assets/Mods')
        self.assertEqual(base['assets/a.png'], b'base a')
        self.assertEqual(base['assets/b.bin'], b'base b')
        self.assertEqual(base['assets/sub/c.txt'], b'base c')
        self.assertIn('SYSTEM.CNF', base)

    def test_mod_gets_base_plus_only_its_overlay(self):
        disc = os.path.join(self.tmp, 'disc')
        make_disc(disc)
        out = os.path.join(self.tmp, 'roots')
        self.run_script(disc, out)
        alpha = tree(os.path.join(out, 'mods', self.hash_of('alpha')))
        self.assertEqual(alpha['assets/a.png'], b'alpha a', 'overlay do mod não substituiu a base')
        self.assertEqual(alpha['assets/new.png'], b'alpha new')
        self.assertEqual(alpha['assets/b.bin'], b'base b', 'arquivo exclusivo da base sumiu')
        self.assertEqual(alpha['assets/sub/c.txt'], b'base c', 'overlay de outro mod vazou (beta)')
        self.assertEqual(alpha['SYSTEM.CNF'], tree(os.path.join(self.tmp, 'disc'))['SYSTEM.CNF'])
        self.assertFalse(any(k.startswith('assets/Mods') for k in alpha),
                         'a imagem do mod duplicou assets/Mods')

    def test_second_mod_isolated_from_first(self):
        disc = os.path.join(self.tmp, 'disc')
        make_disc(disc)
        out = os.path.join(self.tmp, 'roots')
        self.run_script(disc, out)
        beta = tree(os.path.join(out, 'mods', self.hash_of('beta')))
        self.assertEqual(beta['assets/sub/c.txt'], b'beta c')
        self.assertEqual(beta['assets/a.png'], b'base a', 'overlay de alpha vazou para beta')
        self.assertNotIn('assets/new.png', beta, 'arquivo novo de alpha vazou para beta')

    def test_mod_without_assets_is_ignored(self):
        disc = os.path.join(self.tmp, 'disc')
        make_disc(disc)
        out = os.path.join(self.tmp, 'roots')
        self.run_script(disc, out)
        self.assertFalse(os.path.isdir(os.path.join(out, 'mods', self.hash_of('gamma'))))
        with open(os.path.join(out, 'mods.tsv'), encoding='utf-8') as f:
            rows = [l.rstrip('\n').split('\t') for l in f if l.strip()]
        self.assertEqual(sorted(r[1] for r in rows), ['alpha', 'beta'])

    def test_source_disc_is_not_modified(self):
        disc = os.path.join(self.tmp, 'disc')
        make_disc(disc)
        before = tree(disc)
        self.run_script(disc, os.path.join(self.tmp, 'roots'))
        self.assertEqual(tree(disc), before)

    def test_without_mods_base_is_full_copy(self):
        disc = os.path.join(self.tmp, 'disc_nomods')
        make_disc(disc, with_mods=False)
        out = os.path.join(self.tmp, 'roots')
        self.run_script(disc, out)
        self.assertEqual(tree(os.path.join(out, 'base')), tree(disc))
        self.assertEqual(os.listdir(os.path.join(out, 'mods')), [])


if __name__ == '__main__':
    unittest.main(verbosity=2)
