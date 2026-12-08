WebmAlpha * WebmAlpha_scanImpl(int8_t * d, int32_t pos, int32_t end) {
    int64_t scaleNs = 1000000LL;
    int64_t clusterTc = 0;
    bool inEntry = false;
    int32_t curNum = (-1);
    int32_t curType = (-1);
    int32_t curW = 0;
    int32_t curH = 0;
    const char * curCodec = NULL;
    int32_t vTrack = (-1);
    int32_t vW = 0;
    int32_t vH = 0;
    const char * vCodec = NULL;
    int64_t blockPts = 0;
    bool blockOk = false;
    int64_t addId = 1;
    int64_t * pts = J2C_NEWARR(int64_t, 256);
    int32_t * offs = J2C_NEWARR(int32_t, 256);
    int32_t * lens = J2C_NEWARR(int32_t, 256);
    int32_t n = 0;
    while ((pos < end)) {
        {
        int32_t b = (d[pos] & 0xFF);
        if ((b == 0)) {
            break;
        }
        int32_t idLen = ((J2C_nlz(b) - 24) + 1);
        if (((idLen > 4) || ((pos + idLen) >= end))) {
            break;
        }
        int32_t id = 0;
        for (int32_t i = 0; (i < idLen); (i++)) {
            (id = ((id << 8) | (d[(pos + i)] & 0xFF)));
        }
        int32_t sp = (pos + idLen);
        int32_t s0 = (d[sp] & 0xFF);
        if ((s0 == 0)) {
            break;
        }
        int32_t sLen = ((J2C_nlz(s0) - 24) + 1);
        if (((sp + sLen) > end)) {
            break;
        }
        int64_t size = (s0 & ((1 << (8 - sLen)) - 1));
        for (int32_t i = 1; (i < sLen); (i++)) {
            (size = ((size << 8) | (d[(sp + i)] & 0xFF)));
        }
        bool unknown = (size == ((1LL << (7 * sLen)) - 1));
        int32_t dp = (sp + sLen);
        switch (id) {
        case 0x18538067:
        case 0x1549A966:
        case 0x1654AE6B:
        case 0xE0:
        case 0x75A1:
            (pos = dp);
            continue;
        case 0xAE:
            if (((inEntry && (vTrack < 0)) && (curType == 1))) {
                {
                (vTrack = curNum);
                (vCodec = curCodec);
                (vW = curW);
                (vH = curH);
                }
            }
            (inEntry = true);
            (curNum = (-1));
            (curType = (-1));
            (curW = 0);
            (curH = 0);
            (curCodec = NULL);
            (pos = dp);
            continue;
        case 0x1F43B675:
            if (((inEntry && (vTrack < 0)) && (curType == 1))) {
                {
                (vTrack = curNum);
                (vCodec = curCodec);
                (vW = curW);
                (vH = curH);
                }
            }
            (inEntry = false);
            (clusterTc = 0);
            (pos = dp);
            continue;
        case 0xA0:
            (blockOk = false);
            (pos = dp);
            continue;
        case 0xA6:
            (addId = 1);
            (pos = dp);
            continue;
        default:
            break;
        }
        if ((unknown || (size > (end - dp)))) {
            break;
        }
        int32_t sz = ((int32_t)(size));
        switch (id) {
        case 0x2AD7B1:
            (scaleNs = WebmAlpha_readUInt(d, dp, sz));
            break;
        case 0xD7:
            (curNum = ((int32_t)(WebmAlpha_readUInt(d, dp, sz))));
            break;
        case 0x83:
            (curType = ((int32_t)(WebmAlpha_readUInt(d, dp, sz))));
            break;
        case 0xB0:
            (curW = ((int32_t)(WebmAlpha_readUInt(d, dp, sz))));
            break;
        case 0xBA:
            (curH = ((int32_t)(WebmAlpha_readUInt(d, dp, sz))));
            break;
        case 0x86:
            (curCodec = Str_fromBytesRange(d, dp, sz));
            break;
        case 0xE7:
            (clusterTc = WebmAlpha_readUInt(d, dp, sz));
            break;
        case 0xA3:
        case 0xA1:
            {
            (blockOk = false);
            if ((sz < 4)) {
                break;
            }
            int32_t t0 = (d[dp] & 0xFF);
            if ((t0 == 0)) {
                break;
            }
            int32_t tl = ((J2C_nlz(t0) - 24) + 1);
            if (((tl + 3) > sz)) {
                break;
            }
            int64_t tn = (t0 & ((1 << (8 - tl)) - 1));
            for (int32_t i = 1; (i < tl); (i++)) {
                (tn = ((tn << 8) | (d[(dp + i)] & 0xFF)));
            }
            if (((inEntry && (vTrack < 0)) && (curType == 1))) {
                {
                (vTrack = curNum);
                (vCodec = curCodec);
                (vW = curW);
                (vH = curH);
                (inEntry = false);
                }
            }
            if ((tn != vTrack)) {
                break;
            }
            int32_t rel = ((int16_t)((((d[(dp + tl)] & 0xFF) << 8) | (d[((dp + tl) + 1)] & 0xFF))));
            (blockPts = (((clusterTc + rel) * scaleNs) / 1000LL));
            (blockOk = true);
            break;
            }
        case 0xEE:
            (addId = WebmAlpha_readUInt(d, dp, sz));
            break;
        case 0xA5:
            if (((blockOk && (addId == 1)) && (sz > 0))) {
                {
                if ((n == J2C_ALEN(pts))) {
                    {
                    (pts = J2C_arrcopyOf(pts, (n * 2), sizeof(*(pts))));
                    (offs = J2C_arrcopyOf(offs, (n * 2), sizeof(*(offs))));
                    (lens = J2C_arrcopyOf(lens, (n * 2), sizeof(*(lens))));
                    }
                }
                (pts[n] = blockPts);
                (offs[n] = dp);
                (lens[n] = sz);
                (n++);
                }
            }
            break;
        default:
            break;
        }
        (pos = (dp + sz));
        }
    }
    if (((n == 0) || (vCodec == NULL))) {
        return NULL;
    }
    const char * mime = NULL;
    if (Str_eq("V_VP9", vCodec)) {
        (mime = WebmAlpha_MIME_VP9);
    } else if (Str_eq("V_VP8", vCodec)) {
        (mime = WebmAlpha_MIME_VP8);
    } else {
        return NULL;
    }
    return WebmAlpha_new(pts, offs, lens, n, mime, vW, vH);
}
