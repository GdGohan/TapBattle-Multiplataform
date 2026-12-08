#!/usr/bin/env python3
"""tcb_char.py - le e grava os personagens do jogo (charNN.pac): pac, cnv (recortes) e dac (animacoes). Usado por mugen_convert.py."""
import struct


def read_pac(data):
    """[(tag de 4 bytes, dados)]"""
    n = struct.unpack_from('<H', data)[0]
    out = []
    for i in range(n):
        off, size, tag = struct.unpack_from('<II4s', data, 2 + 16 * i)
        base = 2 + 16 * n + off
        out.append((tag, data[base:base + size]))
    return out


def write_pac(entries):
    head, body = struct.pack('<H', len(entries)), b''.join(d for _, d in entries)
    off = 0
    for tag, d in entries:
        head += struct.pack('<II4sI', off, len(d), tag, 0)
        off += len(d)
    return head + body


def read_cnv(d):
    """[(textura, x, y, w, h)] em pixels do jogo; a textura do personagem tem o dobro."""
    return [struct.unpack_from('>Bhhhh', d, i) for i in range(0, len(d) // 9 * 9, 9)]


def write_cnv(rows):
    return b''.join(struct.pack('>Bhhhh', *r) for r in rows)


class Frame:
    """Um quadro ($MPT). rest = bytes depois do SE (movimento, hits, opt), copiados como estao; raz = (rot, alfa, zoomx, zoomy) ou None."""
    __slots__ = ('time', 'img', 'mid', 'wflag', 'se', 'move', 'hits', 'opt', 'raz')


class Act:
    """Uma animacao ($ANO)."""
    __slots__ = ('prio', 'links', 'frames')


def read_dac(d, allow_expanded=False):
    """Devolve [Act ou None]."""
    expanded = len(d) >= 4 and d[-4:] == b'tfm\x02'
    if expanded and not allow_expanded:
        raise ValueError('dac com tempos longos (tfm) nao serve de modelo')
    count, table, data = struct.unpack_from('<HHH', d, 2)
    acts = []
    for i in range(count):
        ptr = struct.unpack_from('<H', d, table + 2 * i)[0]
        if ptr == 0xFFFF:
            acts.append(None)
            continue
        p = data + ptr * 4
        a = Act()
        flags, n = d[p], d[p + 1]
        p += 2
        a.prio = a.links = None
        if flags & 4:
            a.prio = struct.unpack_from('b', d, p)[0]
            p += 1
        if flags & 2:
            k = d[p]
            a.links = [struct.unpack_from('<hhH', d, p + 1 + 6 * j) for j in range(k)]
            p += 1 + 6 * k
        a.frames = [_frame(d, p + 2 * n + struct.unpack_from('<H', d, p + 2 * j)[0], expanded)
                    for j in range(n)]
        acts.append(a)
    return acts


def _read_tfm_value(d, p, expanded):
    first = d[p]
    if expanded and first == 0xFF:
        return struct.unpack_from('<H', d, p + 1)[0], p + 3
    return first, p + 1


def _frame(d, p, expanded=False):
    f = Frame()
    fl = d[p]
    p += 1
    f.time = f.mid = f.wflag = f.se = f.move = f.hits = f.opt = f.raz = None
    if fl & 32:
        f.time, p = _read_tfm_value(d, p, expanded)
    f.img = struct.unpack_from('<h', d, p)[0]
    p += 2
    if fl & 1:
        f.mid = struct.unpack_from('<hh', d, p)
        p += 4
    if fl & 2:
        f.wflag = struct.unpack_from('<H', d, p)[0]
        p += 2
    if fl & 8:
        f.se, p = _read_tfm_value(d, p, expanded)
    if fl & 4:
        size = 1 + 4 * bin(d[p] & 15).count('1')
        f.move = d[p:p + size]
        p += size
    if fl & 16:
        f.hits = []
        n = d[p]
        p += 1
        for _ in range(n):
            t = d[p]
            fmt = '<hhhh' if t & 128 else '<bbBB'
            f.hits.append((t & 127,) + struct.unpack_from(fmt, d, p + 1))
            p += 1 + struct.calcsize(fmt)
    if fl & 64:
        f.opt = d[p:p + 6]
        p += 6
    if fl & 128:
        f.raz = struct.unpack_from('<hhhh', d, p)
    return f


def _pack_frame(f):
    fl, o = 0, b''
    if f.time is not None:
        fl |= 32
        o += bytes([f.time])
    o += struct.pack('<h', f.img)
    if f.mid is not None:
        fl |= 1
        o += struct.pack('<hh', *f.mid)
    if f.wflag is not None:
        fl |= 2
        o += struct.pack('<H', f.wflag)
    if f.se is not None:
        fl |= 8
        o += bytes([f.se])
    if f.move is not None:
        fl |= 4
        o += f.move
    if f.hits is not None:
        fl |= 16
        o += bytes([len(f.hits)])
        for t, x, y, w, h in f.hits:
            if -128 <= x < 128 and -128 <= y < 128 and 0 <= w < 256 and 0 <= h < 256:
                o += struct.pack('<BbbBB', t, x, y, w, h)
            else:
                o += struct.pack('<Bhhhh', t | 128, x, y, w, h)
    if f.opt is not None:
        fl |= 64
        o += f.opt
    if f.raz is not None:
        fl |= 128
        o += struct.pack('<hhhh', *f.raz)
    return bytes([fl]) + o


def write_dac(acts):
    table = b''
    body = b''
    for a in acts:
        if a is None:
            table += b'\xff\xff'
            continue
        body += b'\0' * (-len(body) % 4)
        table += struct.pack('<H', len(body) // 4)
        o = bytes([8 | (4 if a.prio is not None else 0) | (2 if a.links is not None else 0), len(a.frames)])
        if a.prio is not None:
            o += struct.pack('b', a.prio)
        if a.links is not None:
            o += bytes([len(a.links)]) + b''.join(struct.pack('<hhH', *k) for k in a.links)
        offs, fr, seen = b'', b'', {}
        for f in a.frames:
            b = _pack_frame(f)
            if b not in seen:
                seen[b] = len(fr)
                fr += b
            offs += struct.pack('<H', seen[b])
        body += o + offs + fr
    if len(table) % 4 != 0:
        table += b'\xff\xff'
    return b'\x00\x11' + struct.pack('<HHH', len(acts), 8, 8 + len(table)) + table + body


def read_table(d, n):
    """Bloco n do bin (HDAT) como linhas de short."""
    if d.lstrip().startswith((b'BIN_CNV_', b'$COUNT:', b'$HDAT_')):
        raise ValueError('BIN ainda esta em texto Dump (BIN_CNV_); compile o .bin.txt antes de ler')
    if len(d) < 2:
        raise ValueError('BIN truncado: falta o contador de HDATs')
    if not isinstance(n, int) or isinstance(n, bool) or n < 0:
        raise ValueError('indice HDAT invalido: %r' % (n,))
    slot = 2 + 8 * n
    if slot + 4 <= len(d) and d[slot:slot + 4].startswith(b'$inf'):
        raise ValueError('HDAT %d ainda contem marcador textual $info; compile o Dump antes de ler' % n)
    count = struct.unpack_from('<H', d, 0)[0]
    table_end = 2 + 8 * count
    if table_end > len(d):
        raise ValueError('BIN truncado: tabela HDAT declara %d blocos (cabecalho termina em %d, tamanho %d)' %
                         (count, table_end, len(d)))
    if n >= count:
        raise ValueError('HDAT %r fora da tabela BIN (blocos: %d)' % (n, count))
    pos, x, y = struct.unpack_from('<IHH', d, 2 + 8 * n)
    size = 2 * x * y
    if pos < table_end or pos > len(d) or size > len(d) - pos:
        raise ValueError('HDAT %d invalido: offset=%d, colunas=%d, linhas=%d, requer=%d bytes; '
                         'tabela termina em %d, BIN tem %d bytes' %
                         (n, pos, x, y, size, table_end, len(d)))
    return [list(struct.unpack_from('<%dh' % x, d, pos + 2 * x * i)) for i in range(y)]


def write_table(d, n, rows):
    """Troca o bloco n; as linhas novas vao para o fim do bin."""
    d = bytearray(d + b'\0' * (len(d) % 2))
    struct.pack_into('<IHH', d, 2 + 8 * n, len(d), len(rows[0]), len(rows))
    return bytes(d) + b''.join(struct.pack('<%dh' % len(r), *r) for r in rows)
