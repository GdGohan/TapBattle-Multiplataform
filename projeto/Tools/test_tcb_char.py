#!/usr/bin/env python3
"""Regressão: JavaME precisa ler back00.pac cujo DAC usa o formato TFM expandido."""
import io
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tcb_char as tc


def expanded_dac():
    """DAC sintético com 3 ANOs e TIME/SE > 255, terminado em tfm\x02."""
    count = 4  # múltiplo de dois: a tabela fica alinhada em 4 bytes
    ptrs, body = [], bytearray()
    for i in range(3):
        while len(body) % 4:
            body.append(0)
        ptrs.append(len(body) // 4)
        # ANO: flags/nframes, tabela de offsets MPT, depois MPT.
        frame_flags = 32 | 1 | 8  # TIME, MID e SE
        frame = (bytes([frame_flags, 0xFF])
                 + struct.pack('<Hhhh', 600 + i, 0, 0, -333)
                 + bytes([0xFF]) + struct.pack('<H', 700 + i))
        body.extend(bytes([8, 1]) + struct.pack('<H', 0) + frame)
    ptrs.append(0xFFFF)
    header = b'\x00\x11' + struct.pack('<HHH', count, 8, 8 + count * 2)
    table = b''.join(struct.pack('<H', p) for p in ptrs)
    return header + table + body + b'tfm\x02'


def expanded_fighter_dac():
    """DAC expandido com 131 ANOs, cobrindo golpes, efeitos e rosto de fighter()."""
    count = 131
    frame_flags = 32 | 1 | 8  # TIME, MID e SE
    frame = (bytes([frame_flags, 0xFF]) + struct.pack('<Hhhh', 600, 0, 0, 0)
             + bytes([0xFF]) + struct.pack('<H', 700))
    ptrs, body = [], bytearray()
    for _ in range(count):
        while len(body) % 4:
            body.append(0)
        ptrs.append(len(body) // 4)
        body.extend(bytes([0, 1]) + struct.pack('<H', 0) + frame)
    table = b''.join(struct.pack('<H', p) for p in ptrs)
    pad = b'\0' * (-len(table) % 4)
    header = b'\x00\x11' + struct.pack('<HHH', count, 8, 8 + len(table) + len(pad))
    return header + table + pad + body + b'tfm\x02'


def main():
    d = expanded_dac()
    try:
        tc.read_dac(d)
    except ValueError as e:
        assert 'tempos longos' in str(e)
    else:
        raise AssertionError('read_dac sem opt-in deveria manter a recusa para o conversor Mugen')

    acts = tc.read_dac(d, allow_expanded=True)
    assert [a.frames[0].time for a in acts[:3]] == [600, 601, 602]
    assert [a.frames[0].se for a in acts[:3]] == [700, 701, 702]
    assert [a.frames[0].mid for a in acts[:3]] == [(0, -333)] * 3

    # Exercita o caminho exato usado ao compilar JavaME: Pac -> stage -> read_dac.
    from PIL import Image
    sys.path.insert(0, os.path.join(HERE, '..', 'platforms', 'javame'))
    import recursos
    raw_cnv = b'\0' * 4 + struct.pack('<4H', 0, 3, 6, 9) + b'\0' * 64
    png_io = io.BytesIO()
    Image.new('RGBA', (512, 512), (0, 0, 0, 0)).save(png_io, format='PNG')
    pac = tc.write_pac([(b'png\0', png_io.getvalue()), (b'cnv\0', raw_cnv), (b'dac\0', d)])
    import tempfile
    with tempfile.TemporaryDirectory() as tmp:
        path = os.path.join(tmp, 'back00.pac')
        with open(path, 'wb') as f:
            f.write(pac)
        stage = recursos.stage(path, 1.0)
        assert stage.size == (672, 409)

        # Exercita também o caminho de personagens: fighter() deve aceitar o
        # mesmo DAC TFM que stage(), sem alterar a recusa padrão do Mugen.
        char_png = io.BytesIO()
        char_image = Image.new('RGBA', (512, 512), (0, 0, 0, 0))
        char_image.putpixel((0, 0), (255, 255, 255, 255))
        char_image.save(char_png, format='PNG')
        char_bin = bytearray(192)
        struct.pack_into('<H', char_bin, 0, 5)
        struct.pack_into('<IHH', char_bin, 2 + 8 * 3, 100, 1, 1)
        struct.pack_into('<IHH', char_bin, 2 + 8 * 4, 120, 3, 12)
        char_bin[112] = 100
        struct.pack_into('<36h', char_bin, 120, *([0] * 36))
        char_cnv = tc.write_cnv([(0, 0, 0, 2, 2)] * 34)
        char_pac = tc.write_pac([
            (b'png\0', char_png.getvalue()), (b'cnv\0', char_cnv),
            (b'bin\0', bytes(char_bin)), (b'dac\0', expanded_fighter_dac())])
        char_path, out = os.path.join(tmp, 'char00.pac'), os.path.join(tmp, 'fighter')
        os.makedirs(out)
        with open(char_path, 'wb') as f:
            f.write(char_pac)
        recursos.fighter(char_path, out, 0, 1.0)
        assert os.path.getsize(os.path.join(out, 'c0')) > 0
        assert os.path.isfile(os.path.join(out, 'c0.png'))

    print('test_tcb_char: ok')
    return 0


if __name__ == '__main__':
    sys.exit(main())
