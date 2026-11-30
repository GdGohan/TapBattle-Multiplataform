#!/usr/bin/env python3
"""
mp4_to_pmf.py - packages an H.264 MP4 (480x272, baseline) as a PSP PMF.

Pure Python. Reads MP4 boxes, converts AVCC samples to Annex B, and writes
MPEG-PS packs of 2048 bytes behind a 2048-byte PMF header. The header comes
from a template PMF; only the fields that mps2pmf.cpp patches are changed
(size at 12-15, duration at 92-95 and 118-121). Audio is not muxed: the game
plays the OGG separately.
"""
import argparse
import struct
import sys

PACK = 2048
HEADER_SIZE = 2048
SCR_RATE = 90000
MUX_RATE = 24960          # taken from ICON1.PMF (units of 50 bytes/s)
VIDEO_ID = 0xE0
PAD_ID = 0xBE


# ---------------------------------------------------------------- MP4 reader

def _boxes(data, start, end):
    pos = start
    while pos + 8 <= end:
        size, typ = struct.unpack_from('>I4s', data, pos)
        hdr = 8
        if size == 1:
            size = struct.unpack_from('>Q', data, pos + 8)[0]
            hdr = 16
        elif size == 0:
            size = end - pos
        if size < hdr or pos + size > end:
            raise ValueError('bad box %r at %d' % (typ, pos))
        yield typ.decode('latin1'), pos, pos + size, hdr
        pos += size


def _child(data, start, end, name):
    """Returns (payload_start, payload_end) of the first child box named `name`."""
    for typ, s, e, h in _boxes(data, start, end):
        if typ == name:
            return s + h, e
    return None


def _need(data, start, end, name):
    r = _child(data, start, end, name)
    if r is None:
        raise ValueError('missing box ' + name)
    return r


def read_mp4(path):
    data = open(path, 'rb').read()
    moov = _need(data, 0, len(data), 'moov')
    video = None
    for typ, s, e, h in _boxes(data, moov[0], moov[1]):
        if typ != 'trak':
            continue
        mdia = _need(data, s + h, e, 'mdia')
        hdlr = _need(data, mdia[0], mdia[1], 'hdlr')
        if data[hdlr[0] + 8:hdlr[0] + 12] == b'vide':     # handler_type after version/flags and pre_defined
            video = (s + h, e)
            break
    if video is None:
        raise ValueError('no video track')

    mdia = _need(data, video[0], video[1], 'mdia')
    mdhd = _need(data, mdia[0], mdia[1], 'mdhd')
    if data[mdhd[0]] == 1:
        timescale = struct.unpack_from('>I', data, mdhd[0] + 4 + 16)[0]
    else:
        timescale = struct.unpack_from('>I', data, mdhd[0] + 4 + 8)[0]

    minf = _need(data, mdia[0], mdia[1], 'minf')
    stbl = _need(data, minf[0], minf[1], 'stbl')

    stsd = _need(data, stbl[0], stbl[1], 'stsd')
    entry_start = stsd[0] + 8                    # after version/flags and entry_count
    avc = None
    for typ, es, ee, eh in _boxes(data, entry_start, stsd[1]):
        if typ in ('avc1', 'avc3'):
            avc = (es, ee, eh)
            break
    if avc is None:
        raise ValueError('not an H.264 track')
    es, ee, eh = avc
    width, height = struct.unpack_from('>HH', data, es + eh + 24)
    avcc = _need(data, es + eh + 78, ee, 'avcC')
    cfg = data[avcc[0]:avcc[1]]
    profile = cfg[1]
    nal_len = (cfg[4] & 3) + 1
    pos = 6
    sps, pps = [], []
    for _ in range(cfg[5] & 0x1F):
        n = struct.unpack_from('>H', cfg, pos)[0]
        sps.append(cfg[pos + 2:pos + 2 + n])
        pos += 2 + n
    for _ in range(cfg[pos]):
        n = struct.unpack_from('>H', cfg, pos + 1)[0]
        pps.append(cfg[pos + 3:pos + 3 + n])
        pos += 3 + n

    def full(name):
        r = _child(data, stbl[0], stbl[1], name)
        return None if r is None else data[r[0]:r[1]]

    stsz = full('stsz')
    fixed, count = struct.unpack_from('>II', stsz, 4)
    if fixed:
        sizes = [fixed] * count
    else:
        sizes = list(struct.unpack_from('>%dI' % count, stsz, 12))

    stsc = full('stsc')
    n = struct.unpack_from('>I', stsc, 4)[0]
    stsc_entries = [struct.unpack_from('>III', stsc, 8 + 12 * i) for i in range(n)]

    co = full('co64')
    if co is not None:
        m = struct.unpack_from('>I', co, 4)[0]
        chunk_offsets = list(struct.unpack_from('>%dQ' % m, co, 8))
    else:
        co = full('stco')
        m = struct.unpack_from('>I', co, 4)[0]
        chunk_offsets = list(struct.unpack_from('>%dI' % m, co, 8))

    stts = full('stts')
    n = struct.unpack_from('>I', stts, 4)[0]
    stts_entries = [struct.unpack_from('>II', stts, 8 + 8 * i) for i in range(n)]

    ctts = full('ctts')
    ctts_offsets = []
    if ctts is not None:
        ver = ctts[0]
        n = struct.unpack_from('>I', ctts, 4)[0]
        for i in range(n):
            c, o = struct.unpack_from('>Ii' if ver == 1 else '>II', ctts, 8 + 8 * i)
            ctts_offsets.extend([o] * c)

    stss = full('stss')
    sync = None
    if stss is not None:
        n = struct.unpack_from('>I', stss, 4)[0]
        sync = set(struct.unpack_from('>%dI' % n, stss, 8))

    # byte offset of every sample
    offsets = []
    sample = 0
    for ci, co_ in enumerate(chunk_offsets, start=1):
        spc = 0
        for first, per, _ in stsc_entries:
            if first <= ci:
                spc = per
        off = co_
        for _ in range(spc):
            if sample >= count:
                break
            offsets.append(off)
            off += sizes[sample]
            sample += 1

    # decode times, converted to 90 kHz ticks
    dts = []
    t = 0
    for c, d in stts_entries:
        for _ in range(c):
            dts.append(t)
            t += d
    total_ticks = t

    samples = []
    for i in range(count):
        d = dts[i] * SCR_RATE // timescale
        off_ct = ctts_offsets[i] if i < len(ctts_offsets) else 0
        p = (dts[i] + off_ct) * SCR_RATE // timescale
        is_key = (sync is None) or ((i + 1) in sync)
        samples.append((p, d, offsets[i], sizes[i], is_key))

    return {
        'data': data, 'timescale': timescale, 'width': width, 'height': height,
        'profile': profile, 'nal_len': nal_len, 'sps': sps, 'pps': pps,
        'samples': samples, 'duration_s': total_ticks / timescale,
    }


def avcc_to_annexb(sample_bytes, nal_len, is_key, sps, pps):
    out = bytearray()
    types = set()
    pos = 0
    while pos < len(sample_bytes):
        n = int.from_bytes(sample_bytes[pos:pos + nal_len], 'big')
        pos += nal_len
        nal = sample_bytes[pos:pos + n]
        pos += n
        types.add(nal[0] & 0x1F)
        out += b'\x00\x00\x00\x01' + nal
    head = bytearray(b'\x00\x00\x00\x01\x09\xf0')          # access unit delimiter
    if is_key and 7 not in types:
        for s in sps:
            head += b'\x00\x00\x00\x01' + s
        for p in pps:
            head += b'\x00\x00\x00\x01' + p
    return bytes(head + out)


# ---------------------------------------------------------- MPEG-PS writer

def pack_header(scr):
    scr &= (1 << 33) - 1
    b = bytearray(14)
    b[0:4] = b'\x00\x00\x01\xba'
    b[4] = 0x40 | (((scr >> 30) & 0x07) << 3) | 0x04 | ((scr >> 28) & 0x03)
    b[5] = (scr >> 20) & 0xFF
    b[6] = (((scr >> 15) & 0x1F) << 3) | 0x04 | ((scr >> 13) & 0x03)
    b[7] = (scr >> 5) & 0xFF
    b[8] = ((scr & 0x1F) << 3) | 0x04
    b[9] = 0x01
    b[10] = (MUX_RATE >> 14) & 0xFF
    b[11] = (MUX_RATE >> 6) & 0xFF
    b[12] = ((MUX_RATE & 0x3F) << 2) | 0x03
    b[13] = 0xF8
    return bytes(b)


def system_header():
    rate_bound = MUX_RATE
    body = bytes([
        0x80 | ((rate_bound >> 15) & 0x7F),
        (rate_bound >> 7) & 0xFF,
        ((rate_bound & 0x7F) << 1) | 0x01,
        0x00,                       # audio_bound 0, no fixed/CSPS
        0x21,                       # locks off, marker, video_bound 1
        0x7F,                       # packet_rate_restriction off
        VIDEO_ID,
        0xC0 | (1 << 5) | ((230 >> 8) & 0x1F),
        230 & 0xFF,
    ])
    return b'\x00\x00\x01\xbb' + struct.pack('>H', len(body)) + body


def pes(stream_id, payload, pts=None):
    if pts is None:
        head = bytes([0x80, 0x00, 0x00])
    else:
        p = pts & ((1 << 33) - 1)
        ts = bytes([
            0x21 | ((p >> 29) & 0x0E),
            (p >> 22) & 0xFF,
            ((p >> 14) & 0xFE) | 0x01,
            (p >> 7) & 0xFF,
            ((p << 1) & 0xFE) | 0x01,
        ])
        head = bytes([0x80, 0x80, 0x05]) + ts
    length = len(head) + len(payload)
    return b'\x00\x00\x01' + bytes([stream_id]) + struct.pack('>H', length) + head + payload


def pes_raw_padding(total):
    # padding stream packet occupying exactly `total` bytes (total >= 6)
    payload_len = total - 6
    return b'\x00\x00\x01' + bytes([PAD_ID]) + struct.pack('>H', payload_len) + b'\xff' * payload_len


PES_HDR_PTS = 14     # start code + id + length (6) + flags (2) + data length (1) + PTS (5)
PES_HDR_NOPTS = 9    # same without PTS


def build_ps(samples_iter):
    """samples_iter yields (pts90k, annexb_bytes). Returns the MPEG-PS bytes.
    Every output pack is exactly PACK bytes and starts with a pack header."""
    out = bytearray()
    pack = None
    has_system = True

    for pts, au in samples_iter:
        off = 0
        first = True
        while off < len(au):
            if pack is None:
                pack = bytearray(pack_header(pts))
                if has_system:
                    pack += system_header()
                    has_system = False
            rem = PACK - len(pack)
            hdr = PES_HDR_PTS if first else PES_HDR_NOPTS
            payload = min(len(au) - off, rem - hdr)
            leftover = rem - hdr - payload
            if 0 < leftover < 6:
                # a trailing gap must be 0 or at least 6 bytes (room for a padding packet)
                payload -= 6 - leftover
            if payload <= 0:
                if rem < 6:
                    raise RuntimeError('pack gap too small (%d)' % rem)
                pack += pes_raw_padding(rem)
            else:
                pack += pes(VIDEO_ID, au[off:off + payload], pts if first else None)
                off += payload
                first = False
            if len(pack) == PACK:
                out += pack
                pack = None
    if pack is not None:
        rem = PACK - len(pack)
        if rem < 6:
            raise RuntimeError('last pack gap too small (%d)' % rem)
        pack += pes_raw_padding(rem)
        out += pack
    return bytes(out)


# --------------------------------------------------------------- header

def make_header(template_path, ps_size, duration_s):
    hdr = bytearray(open(template_path, 'rb').read(HEADER_SIZE))
    if len(hdr) != HEADER_SIZE or hdr[:4] != b'PSMF':
        raise ValueError('template is not a PMF header')
    hdr[12:16] = struct.pack('>I', ps_size)
    total = int(duration_s)
    minutes, seconds = divmod(total, 60)
    totaltime = (minutes * 60 + seconds) * 108000   # same formula as mps2pmf.cpp
    for off in (92, 118):
        hdr[off:off + 4] = struct.pack('>I', totaltime & 0xFFFFFFFF)
    return bytes(hdr)


# --------------------------------------------------------------- main

def convert(src, dst, template):
    mp4 = read_mp4(src)
    if (mp4['width'], mp4['height']) != (480, 272):
        raise SystemExit('ERROR: video is %dx%d, expected 480x272' % (mp4['width'], mp4['height']))
    if mp4['profile'] != 66:
        print('WARNING: H.264 profile_idc is %d; the PSP path is safest with baseline (66)' % mp4['profile'])

    data = mp4['data']

    def aus():
        for p, d, off, size, key in mp4['samples']:
            yield p, avcc_to_annexb(data[off:off + size], mp4['nal_len'], key, mp4['sps'], mp4['pps'])

    ps = build_ps(aus())
    header = make_header(template, len(ps), mp4['duration_s'])
    with open(dst, 'wb') as f:
        f.write(header)
        f.write(ps)
    print('OK: %s (%d frames, %.2f s, %d bytes)' % (dst, len(mp4['samples']), mp4['duration_s'], len(header) + len(ps)))


def main():
    ap = argparse.ArgumentParser(description='MP4 (H.264 480x272 baseline) to PSP PMF, pure Python.')
    ap.add_argument('input')
    ap.add_argument('-o', '--output', required=True)
    ap.add_argument('-t', '--template', required=True, help='a PMF whose 2048-byte header is reused')
    args = ap.parse_args()
    try:
        convert(args.input, args.output, args.template)
    except (ValueError, RuntimeError, OSError) as e:
        print('ERROR:', e)
        sys.exit(1)


if __name__ == '__main__':
    main()
