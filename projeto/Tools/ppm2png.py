#!/usr/bin/env python3
"""Converte capturas .ppm (P6) do harness do PC para .png, sem dependencias.
    ppm2png.py <arquivo.ppm|pasta> [...]"""
import os
import struct
import sys
import zlib


def convert(p):
    with open(p, 'rb') as f:
        data = f.read()
    parts, pos = [], 0
    while len(parts) < 4:
        while data[pos:pos + 1].isspace():
            pos += 1
        end = pos
        while not data[end:end + 1].isspace():
            end += 1
        parts.append(data[pos:end])
        pos = end
    pos += 1
    w, h = int(parts[1]), int(parts[2])
    px = data[pos:pos + w * h * 3]
    raw = b''.join(b'\x00' + px[y * w * 3:(y + 1) * w * 3] for y in range(h))
    def chunk(t, b):
        return struct.pack('>I', len(b)) + t + b + struct.pack('>I', zlib.crc32(t + b) & 0xffffffff)
    png = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0)) + chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b'')
    out = os.path.splitext(p)[0] + '.png'
    with open(out, 'wb') as f:
        f.write(png)
    return out


for a in sys.argv[1:]:
    items = [os.path.join(a, x) for x in sorted(os.listdir(a)) if x.endswith('.ppm')] if os.path.isdir(a) else [a]
    for i in items:
        print(convert(i))
