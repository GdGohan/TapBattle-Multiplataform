#!/usr/bin/env python3
"""Teste do PacTool (Tools/pac_tool): PAC sintetico -> dump -> build -> volta, e
a compilacao do Dump/ usada pelos montadores (Tools/pac_tool.py).

Precisa de java/javac (o CI JavaME tem o JDK 17); sem eles o teste é pulado.
Os dados são sintéticos: nada de assets reais do jogo.
"""
import os
import shutil
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import pac_tool as PT

JAR = os.path.join(HERE, 'pac_tool', 'build', 'PacTool.jar')

TYPES = {'png': b'png\0', 'bin': b'bin\0', 'cnv': b'cnv\0', 'dac': b'dac\0', 'spr': b'spr\0', 'gdt': b'gdt\0'}

# PNG 1x1 RGBA válido (o dump do PNG é copiado tal e qual).
TINY_PNG = bytes.fromhex(
    '89504e470d0a1a0a0000000d49484452000000010000000108060000001f15c489'
    '0000000d4944415478da63f8ffff3f0005fe02fea7d6a1a20000000049454e44ae426082')


def build_pac(entries):
    """PAC: u16 count + por segmento {u32 off, u32 size, 8 bytes tipo} + payloads."""
    offset, head, body = 0, [], []
    for typ, data in entries:
        head.append(struct.pack('<II8s', offset, len(data), TYPES[typ].ljust(8, b'\0')))
        body.append(data)
        offset += len(data)
    return struct.pack('<H', len(entries)) + b''.join(head) + b''.join(body)


def segment_data(pac, index):
    count = struct.unpack_from('<H', pac)[0]
    offset, size = struct.unpack_from('<II', pac, 2 + 16 * index)
    start = 2 + 16 * count + offset
    return pac[start:start + size]


def bin_pac(blocks, cols=None, gap=0):
    """gamedata.pac sintetico: cnv vazio + "dac" (na verdade um BIN).

    blocks = lista de bytes; gap > 0 deixa folga entre um HDAT e o proximo (o
    caso em que a verificacao bloco a bloco passava e o arquivo inteiro nao).
    """
    n = len(blocks)
    cols = cols or [4] * n
    payload = b''
    offsets = []
    for i, b in enumerate(blocks):
        offsets.append(2 + 8 * n + len(payload))
        payload += b + (b'\xEE' * gap if i + 1 < n else b'')
    head = b''.join(struct.pack('<IHH', off, cols[i], 1) for i, off in enumerate(offsets))
    data = struct.pack('<H', n) + head + payload
    return build_pac([('cnv', b''), ('dac', data)])


def pactool(*args, **kw):
    return PT.run(JAR, *args, check=False, quiet=True, **kw)


def check(pac_path):
    """check = dump + build + comparacao byte a byte (0 = identico)."""
    p = pactool('check', pac_path)
    assert p.returncode == 0, 'check falhou (%d) em %s: %s' % (p.returncode, pac_path, p.stdout + p.stderr)


def roundtrip(pac_path, work):
    """dump -> build tem de devolver exatamente os mesmos bytes."""
    out = os.path.join(work, 'dump')
    p = pactool('dump', pac_path, out)
    assert p.returncode == 0, p.stdout + p.stderr
    name = os.path.splitext(os.path.basename(pac_path))[0]
    pack_dir = os.path.join(out, name)
    assert os.path.isdir(pack_dir), 'dump nao criou ' + pack_dir
    back = os.path.join(work, name + '.back.pac')
    p = pactool('build', pack_dir, back)
    assert p.returncode == 0, p.stdout + p.stderr
    a = open(pac_path, 'rb').read()
    b = open(back, 'rb').read()
    assert a == b, 'dump+build nao reproduziu %s (%d != %d bytes)' % (name, len(a), len(b))
    return pack_dir


def main():
    java = shutil.which('java') or os.environ.get('JAVA')
    javac = shutil.which('javac')
    if not java or not javac:
        print('pulado: java/javac nao encontrados (o CI JavaME instala o JDK 17)')
        return 0
    if not os.path.isfile(JAR) or '--rebuild' in sys.argv:
        subprocess.check_call([sys.executable, os.path.join(HERE, 'pac_tool', 'build.py')])

    with tempfile.TemporaryDirectory() as d:
        wa, wb = os.path.join(d, 'a'), os.path.join(d, 'b')
        os.makedirs(wa)
        os.makedirs(wb)

        # 1) gamedata com folga entre os HDATs (o caso que quebrava o arquivo inteiro)
        gd = os.path.join(d, 'gamedata.pac')
        open(gd, 'wb').write(bin_pac([b'\x01\x02\x03\x04', b'\x0A\x0B\x0C\x0D'], gap=6))
        check(gd)
        roundtrip(gd, wa)

        # 1b) forma real recebida do usuário: CNV parcial de 1 byte, DAC válido
        # e segmento GDT. O CNV deve ficar bruto e o GDT deve voltar ao PAC.
        real_dir = os.path.join(d, 'real-layout')
        os.makedirs(real_dir)
        realish = os.path.join(real_dir, 'gamedata.pac')
        source = bin_pac([b'\x01\x02\x03\x04'])
        dac = segment_data(source, 1)
        gdt = b'gdt1.00 ' + bytes(range(128))
        open(realish, 'wb').write(build_pac([('cnv', b'\0'), ('dac', dac), ('gdt', gdt)]))
        check(realish)
        real_dump = roundtrip(realish, os.path.join(d, 'real-roundtrip'))
        assert os.path.isfile(os.path.join(real_dump, '000.cnv'))
        assert not os.path.isfile(os.path.join(real_dump, '000.cnv.txt'))
        assert open(os.path.join(real_dump, '000.gdt'), 'rb').read() == gdt

        # 2) char00 com o layout do jogo: BIN (tabela de sprites) + PNG (atlas).
        # Nomes charNN/cardNNN/backNN tem tipos fixos por indice; pac sem nome
        # especial nao tem Dump reversivel (o extractor só entende esses).
        ch = os.path.join(d, 'char00.pac')
        open(ch, 'wb').write(build_pac([('bin', struct.pack('<H', 0)), ('png', TINY_PNG)]))
        check(ch)
        roundtrip(ch, wb)

        # 3) pac_tool.prepare_assets: assets/ com Dump/ vira uma vista com os .pac
        assets = os.path.join(d, 'assets')
        os.makedirs(os.path.join(assets, 'Dump', 'gamedata'))
        open(os.path.join(assets, 'font.ttf'), 'wb').write(b'ttf')
        p = pactool('dump', gd, os.path.join(assets, 'Dump'))
        assert p.returncode == 0, p.stdout + p.stderr
        view, cleanup = PT.prepare_assets(assets, JAR)
        try:
            pacs = [f for f in os.listdir(view) if f.endswith('.pac')]
            assert 'gamedata.pac' in pacs, 'prepare_assets nao gerou gamedata.pac: %s' % pacs
            assert not os.path.isdir(os.path.join(view, 'Dump')), 'a pasta Dump vazou para a vista'
            assert os.path.isfile(os.path.join(view, 'font.ttf'))
        finally:
            cleanup()

        # 4) sem Dump, prepare_assets devolve a propria pasta
        plain = os.path.join(d, 'plain')
        os.makedirs(plain)
        v2, c2 = PT.prepare_assets(plain)
        c2()
        assert os.path.abspath(v2) == os.path.abspath(plain)

        # 5) mod que traz só .pac prontos (sem Dump/): os arquivos passam como
        # estão; nada é compilado e o PacTool.jar nem é consultado.
        prontos = os.path.join(d, 'prontos')
        os.makedirs(prontos)
        open(os.path.join(prontos, 'gamedata.pac'), 'wb').write(bin_pac([b'\x01\x02']))
        open(os.path.join(prontos, 'custom.pac'), 'wb').write(build_pac([('bin', b'\x00\x00')]))
        v3, c3 = PT.prepare_assets(prontos, jar='/nao/existe/PacTool.jar')
        c3()
        assert os.path.abspath(v3) == os.path.abspath(prontos)

        # 6) misturado: um .pac pronto + um pack só em Dump/ -> a vista tem os dois
        misto = os.path.join(d, 'misto')
        os.makedirs(os.path.join(misto, 'Dump', 'char00'))
        open(os.path.join(misto, 'custom.pac'), 'wb').write(build_pac([('bin', b'\x00\x00')]))
        p = pactool('dump', ch, os.path.join(misto, 'Dump'))
        assert p.returncode == 0, p.stdout + p.stderr
        v4, c4 = PT.prepare_assets(misto, JAR)
        try:
            pacs = sorted(f for f in os.listdir(v4) if f.endswith('.pac'))
            assert pacs == ['char00.pac', 'custom.pac'], 'vista do misto: %s' % pacs
            assert not os.path.isdir(os.path.join(v4, 'Dump'))
        finally:
            c4()

        # 7) mesmo nome em assets/ e Dump/: vale o Dump (regra do jogo)
        ambos = os.path.join(d, 'ambos')
        os.makedirs(os.path.join(ambos, 'Dump', 'gamedata'))
        outro = os.path.join(d, 'outro.pac')
        open(outro, 'wb').write(bin_pac([b'\xAA\xBB\xCC\xDD']))
        shutil.copyfile(outro, os.path.join(ambos, 'gamedata.pac'))
        p = pactool('dump', gd, os.path.join(ambos, 'Dump'))
        assert p.returncode == 0, p.stdout + p.stderr
        v5, c5 = PT.prepare_assets(ambos, JAR)
        try:
            a = open(os.path.join(v5, 'gamedata.pac'), 'rb').read()
            assert a == open(gd, 'rb').read(), 'o .pac de assets/ venceu o Dump'
        finally:
            c5()

    print('test_pac_tool: ok')
    return 0


if __name__ == '__main__':
    sys.exit(main())
