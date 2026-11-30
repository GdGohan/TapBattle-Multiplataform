/* j2c v4: WebmAlpha */
#include "j2c_all.h"

const char * WebmAlpha_MIME_VP8;
const char * WebmAlpha_MIME_VP9;
int32_t WebmAlpha_ID_EBML;
int32_t WebmAlpha_ID_SEGMENT;
int32_t WebmAlpha_ID_INFO;
int32_t WebmAlpha_ID_TIMECODESCALE;
int32_t WebmAlpha_ID_TRACKS;
int32_t WebmAlpha_ID_TRACKENTRY;
int32_t WebmAlpha_ID_TRACKNUMBER;
int32_t WebmAlpha_ID_TRACKTYPE;
int32_t WebmAlpha_ID_CODECID;
int32_t WebmAlpha_ID_VIDEO;
int32_t WebmAlpha_ID_PIXELWIDTH;
int32_t WebmAlpha_ID_PIXELHEIGHT;
int32_t WebmAlpha_ID_CLUSTER;
int32_t WebmAlpha_ID_TIMECODE;
int32_t WebmAlpha_ID_SIMPLEBLOCK;
int32_t WebmAlpha_ID_BLOCKGROUP;
int32_t WebmAlpha_ID_BLOCK;
int32_t WebmAlpha_ID_BLOCKADDITIONS;
int32_t WebmAlpha_ID_BLOCKMORE;
int32_t WebmAlpha_ID_BLOCKADDID;
int32_t WebmAlpha_ID_BLOCKADDITIONAL;
void WebmAlpha___init(WebmAlpha *self, int64_t * p, int32_t * o, int32_t * l, int32_t n, const char * mime, int32_t w, int32_t h) {
    if (!self) return;
    (self->ptsUs = p);
    (self->offset = o);
    (self->length = l);
    (self->count = n);
    (self->mime = J2C_strkeep(mime));
    (self->width = w);
    (self->height = h);
    int64_t last = ((n > 0) ? p[(n - 1)] : 0);
    int64_t step = ((n > 1) ? fmax(1000, (p[(n - 1)] - p[(n - 2)])) : 33333);
    (self->durationUs = (last + step));
}

WebmAlpha *WebmAlpha_new(int64_t * p, int32_t * o, int32_t * l, int32_t n, const char * mime, int32_t w, int32_t h) {
    WebmAlpha *self = (WebmAlpha *)J2C_OBJECT_CALLOC(1, sizeof(WebmAlpha));
    if (!self) return NULL;
    self->__cls = WebmAlpha_CLSID;
    WebmAlpha___init(self, p, o, l, n, mime, w, h);
    return self;
}

/* completo: 0 TODO */
WebmAlpha * WebmAlpha_scan(int8_t * d, int32_t off, int32_t len) {
    if (((((d == NULL) || (off < 0)) || (len < 8)) || ((off + len) > J2C_ALEN(d)))) {
        return NULL;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return WebmAlpha_scanImpl(d, off, (off + len));
}

/* parcial: 20 TODO */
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
        int32_t idLen = (((intptr_t)(J2C_TODO("Java boxed static API", "Integer.numberOfLeadingZeros")) - (intptr_t)(24)) + 1);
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
        int32_t sLen = (((intptr_t)(J2C_TODO("Java boxed static API", "Integer.numberOfLeadingZeros")) - (intptr_t)(24)) + 1);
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
            int32_t tl = (((intptr_t)(J2C_TODO("Java boxed static API", "Integer.numberOfLeadingZeros")) - (intptr_t)(24)) + 1);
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
                    (pts = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
                    (offs = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
                    (lens = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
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

/* completo: 0 TODO */
int64_t WebmAlpha_readUInt(int8_t * d, int32_t p, int32_t sz) {
    int64_t v = 0;
    for (int32_t i = 0; ((i < sz) && (i < 8)); (i++)) {
        (v = ((v << 8) | (d[(p + i)] & 0xFF)));
    }
    return v;
}

void WebmAlpha__clinit(void) {
    WebmAlpha_MIME_VP8 = "video/x-vnd.on2.vp8";
    WebmAlpha_MIME_VP9 = "video/x-vnd.on2.vp9";
    WebmAlpha_ID_EBML = 0x1A45DFA3;
    WebmAlpha_ID_SEGMENT = 0x18538067;
    WebmAlpha_ID_INFO = 0x1549A966;
    WebmAlpha_ID_TIMECODESCALE = 0x2AD7B1;
    WebmAlpha_ID_TRACKS = 0x1654AE6B;
    WebmAlpha_ID_TRACKENTRY = 0xAE;
    WebmAlpha_ID_TRACKNUMBER = 0xD7;
    WebmAlpha_ID_TRACKTYPE = 0x83;
    WebmAlpha_ID_CODECID = 0x86;
    WebmAlpha_ID_VIDEO = 0xE0;
    WebmAlpha_ID_PIXELWIDTH = 0xB0;
    WebmAlpha_ID_PIXELHEIGHT = 0xBA;
    WebmAlpha_ID_CLUSTER = 0x1F43B675;
    WebmAlpha_ID_TIMECODE = 0xE7;
    WebmAlpha_ID_SIMPLEBLOCK = 0xA3;
    WebmAlpha_ID_BLOCKGROUP = 0xA0;
    WebmAlpha_ID_BLOCK = 0xA1;
    WebmAlpha_ID_BLOCKADDITIONS = 0x75A1;
    WebmAlpha_ID_BLOCKMORE = 0xA6;
    WebmAlpha_ID_BLOCKADDID = 0xEE;
    WebmAlpha_ID_BLOCKADDITIONAL = 0xA5;
}

