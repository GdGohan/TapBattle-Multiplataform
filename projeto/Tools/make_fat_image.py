#!/usr/bin/env python3
"""Gera uma imagem de disco FAT16 (com MBR) a partir de uma pasta, so com a biblioteca padrao.
Uso: make_fat_image.py <pasta> <saida.bin> [tamanho_MB]   (conteudo da pasta vai para a raiz da imagem)
Serve ao NDS/DSi (SD do melonDS: [DSi.SD] ImagePath) e a qualquer plataforma que precise de um cartao virtual.
Nomes longos (LFN) suportados; sem timestamps reais (data fixa)."""
import os, struct, sys

SECT = 512
CLUS_SECTORS = 8          # 4 KB por cluster: FAT16 aceita ate ~256 MB assim
RES = 4
ROOT_ENTRIES = 512
DATE = (2026 - 1980) << 9 | 12 << 5 | 6
TIME = 12 << 11


def lfn_checksum(n11):
    s = 0
    for c in n11:
        s = (((s & 1) << 7) + (s >> 1) + c) & 0xFF
    return s


def short_name(name, used):
    base, _, ext = name.rpartition('.') if '.' in name else (name, '', '')
    clean = lambda t: ''.join(c for c in t.upper() if c.isalnum() or c in '_-$')[:8]
    b = clean(base) or 'F'
    e = ''.join(c for c in ext.upper() if c.isalnum())[:3]
    cand = (b + ' ' * 8)[:8] + (e + ' ' * 3)[:3]
    ok = name.upper() == (b + ('.' + e if e else '')) and name == name.upper()
    i = 1
    while cand in used:
        t = '~%d' % i
        cand = (b[:8 - len(t)] + t + ' ' * 8)[:8] + (e + ' ' * 3)[:3]
        i += 1
    used.add(cand)
    return cand.encode('ascii'), ok


def entries_for(name, short, needs_lfn, attr, cluster, size):
    out = b''
    if needs_lfn:
        u = name.encode('utf-16-le')
        chars = [u[i:i + 2] for i in range(0, len(u), 2)]
        chars.append(b'\x00\x00')
        while len(chars) % 13:
            chars.append(b'\xff\xff')
        n = len(chars) // 13
        cs = lfn_checksum(short)
        for seq in range(n, 0, -1):
            c = chars[(seq - 1) * 13:seq * 13]
            order = seq | (0x40 if seq == n else 0)
            out += (struct.pack('<B', order) + b''.join(c[0:5]) + struct.pack('<BBB', 0x0F, 0, cs)
                    + b''.join(c[5:11]) + b'\x00\x00' + b''.join(c[11:13]))
    out += struct.pack('<11sBBBHHHHHHHI', short, attr, 0, 0, TIME, DATE, DATE, 0, TIME, DATE, cluster, size)
    return out


class Img:
    def __init__(self, mb):
        self.total = mb * 1024 * 1024 // SECT
        # FAT16: clusters = (total - res - root - fat) / 8; iterar o tamanho da FAT
        self.root_sectors = ROOT_ENTRIES * 32 // SECT
        fat_sec = 1
        while True:
            data_sec = self.total - 1 - RES - self.root_sectors - 2 * fat_sec  # 1 = MBR (particao comeca no setor 1)
            clusters = data_sec // CLUS_SECTORS
            need = ((clusters + 2) * 2 + SECT - 1) // SECT
            if need <= fat_sec:
                break
            fat_sec = need
        self.fat_sec = fat_sec
        self.clusters = clusters
        if not 4085 <= clusters <= 65524:
            raise SystemExit('tamanho invalido para FAT16 (%d clusters); use 64..250 MB' % clusters)
        self.fat = [0] * (clusters + 2)
        self.fat[0], self.fat[1] = 0xFFF8, 0xFFFF
        self.next = 2
        self.data = bytearray()   # area de dados
        self.first_data = 1 + RES + 2 * fat_sec + self.root_sectors

    def alloc(self, payload):
        n = max(1, (len(payload) + CLUS_SECTORS * SECT - 1) // (CLUS_SECTORS * SECT))
        if self.next + n > self.clusters + 2:
            raise SystemExit('imagem cheia: aumente o tamanho')
        first = self.next
        for i in range(n):
            self.fat[first + i] = first + i + 1 if i < n - 1 else 0xFFFF
        self.next += n
        pad = n * CLUS_SECTORS * SECT - len(payload)
        self.data += payload + b'\x00' * pad
        return first

    def dir_blob(self, path, parent_cluster, is_root):
        used, blob, items = set(), b'', []
        for name in sorted(os.listdir(path)):
            full = os.path.join(path, name)
            short, simple = short_name(name, used)
            if os.path.isdir(full):
                items.append((name, short, simple, 0x10, full))
            else:
                items.append((name, short, simple, 0x20, full))
        # primeiro aloca subpastas/arquivos (precisa dos clusters para montar a entrada)
        ents = []
        for name, short, simple, attr, full in items:
            if attr == 0x10:
                cl = self.make_dir(full, 0, None)
                ents.append((name, short, simple, attr, cl, 0))
            else:
                with open(full, 'rb') as f:
                    payload = f.read()
                cl = self.alloc(payload) if payload else 0
                ents.append((name, short, simple, attr, cl, len(payload)))
        return ents

    def make_dir(self, path, parent, _):
        ents = self.dir_blob(path, parent, False)
        # reserva o cluster da pasta antes de gerar '.' e '..'
        raw_entries = b''.join(entries_for(n, s, not simple, a, c, sz) for n, s, simple, a, c, sz in ents)
        size_needed = 64 + len(raw_entries)
        cl = self.alloc(b'\x00' * size_needed)
        dots = (struct.pack('<11sBBBHHHHHHHI', b'.          ', 0x10, 0, 0, TIME, DATE, DATE, 0, TIME, DATE, cl, 0)
                + struct.pack('<11sBBBHHHHHHHI', b'..         ', 0x10, 0, 0, TIME, DATE, DATE, 0, TIME, DATE, parent, 0))
        blob = dots + raw_entries
        off = (cl - 2) * CLUS_SECTORS * SECT
        # ajusta '..' dos filhos: nao necessario para leitura
        self.data[off:off + len(blob)] = blob
        return cl

    def build(self, root):
        ents = self.dir_blob(root, 0, True)
        rootblob = b''.join(entries_for(n, s, not simple, a, c, sz) for n, s, simple, a, c, sz in ents)
        if len(rootblob) > ROOT_ENTRIES * 32:
            raise SystemExit('raiz com entradas demais')
        rootblob += b'\x00' * (ROOT_ENTRIES * 32 - len(rootblob))
        part_sectors = self.total - 1
        bpb = struct.pack('<3s8sHBHBHHBHHHIIBBBI11s8s', b'\xEB\x3C\x90', b'MSDOS5.0', SECT, CLUS_SECTORS, RES, 2, ROOT_ENTRIES,
                          0, 0xF8, self.fat_sec, 63, 255, 1, part_sectors, 0x80, 0, 0x29, 0x1234ABCD, b'TAPBATTLE  ', b'FAT16   ')
        boot = bpb + b'\x00' * (510 - len(bpb)) + b'\x55\xAA'
        fatb = b''.join(struct.pack('<H', v) for v in self.fat)
        fatb += b'\x00' * (self.fat_sec * SECT - len(fatb))
        mbr = bytearray(SECT)
        mbr[446:462] = struct.pack('<BBBBBBBBII', 0x80, 0, 2, 0, 0x06, 254, 255, 255, 1, part_sectors)
        mbr[510:512] = b'\x55\xAA'
        out = bytes(mbr) + boot + b'\x00' * ((RES - 1) * SECT) + fatb + fatb + rootblob + bytes(self.data)
        out += b'\x00' * (self.total * SECT - len(out))
        return out


def main():
    if len(sys.argv) < 3:
        raise SystemExit(__doc__)
    mb = int(sys.argv[3]) if len(sys.argv) > 3 else 200
    img = Img(mb)
    blob = img.build(sys.argv[1])
    with open(sys.argv[2], 'wb') as f:
        f.write(blob)
    print('imagem %s: %d MB, %d arquivos/pastas na raiz' % (sys.argv[2], mb, len(os.listdir(sys.argv[1]))))


if __name__ == '__main__':
    main()
