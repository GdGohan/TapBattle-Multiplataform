/* j2c v4: FormatDetector */
#include "j2c_all.h"

int32_t FormatDetector_UNKNOWN;
int32_t FormatDetector_PNG;
int32_t FormatDetector_APNG;
int32_t FormatDetector_JPEG;
int32_t FormatDetector_GIF;
int32_t FormatDetector_WEBP;
int32_t FormatDetector_MP4;
int32_t FormatDetector_WEBM;
void FormatDetector___init(FormatDetector *self) {
    if (!self) return;
}

FormatDetector *FormatDetector_new(void) {
    FormatDetector *self = (FormatDetector *)J2C_OBJECT_CALLOC(1, sizeof(FormatDetector));
    if (!self) return NULL;
    self->__cls = FormatDetector_CLSID;
    FormatDetector___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t FormatDetector_detect__0(int8_t * d) {
    return ((d == NULL) ? FormatDetector_UNKNOWN : FormatDetector_detect__1(d, 0, J2C_ALEN(d)));
}

/* completo: 0 TODO */
int32_t FormatDetector_detect__1(int8_t * d, int32_t off, int32_t len) {
    if ((((((d == NULL) || (off < 0)) || (len < 4)) || (len > J2C_ALEN(d))) || (off > (J2C_ALEN(d) - len)))) {
        return FormatDetector_UNKNOWN;
    }
    int32_t b0 = (d[off] & 0xFF);
    int32_t b1 = (d[(off + 1)] & 0xFF);
    int32_t b2 = (d[(off + 2)] & 0xFF);
    int32_t b3 = (d[(off + 3)] & 0xFF);
    if ((((((((len >= 6) && (b0 == 'G')) && (b1 == 'I')) && (b2 == 'F')) && (b3 == '8')) && ((d[(off + 4)] == '7') || (d[(off + 4)] == '9'))) && (d[(off + 5)] == 'a'))) {
        return FormatDetector_GIF;
    }
    if ((((((((((len >= 8) && (b0 == 0x89)) && (b1 == 'P')) && (b2 == 'N')) && (b3 == 'G')) && ((d[(off + 4)] & 0xFF) == 0x0D)) && ((d[(off + 5)] & 0xFF) == 0x0A)) && ((d[(off + 6)] & 0xFF) == 0x1A)) && ((d[(off + 7)] & 0xFF) == 0x0A))) {
        {
        return (FormatDetector_hasActl(d, off, len) ? FormatDetector_APNG : FormatDetector_PNG);
        }
    }
    if ((((b0 == 0xFF) && (b1 == 0xD8)) && (b2 == 0xFF))) {
        return FormatDetector_JPEG;
    }
    if (((((b0 == 0x1A) && (b1 == 0x45)) && (b2 == 0xDF)) && (b3 == 0xA3))) {
        return FormatDetector_WEBM;
    }
    if ((((((((((len >= 12) && (b0 == 'R')) && (b1 == 'I')) && (b2 == 'F')) && (b3 == 'F')) && (d[(off + 8)] == 'W')) && (d[(off + 9)] == 'E')) && (d[(off + 10)] == 'B')) && (d[(off + 11)] == 'P'))) {
        return FormatDetector_WEBP;
    }
    if ((len >= 12)) {
        {
        int32_t t0 = d[(off + 4)];
        int32_t t1 = d[(off + 5)];
        int32_t t2 = d[(off + 6)];
        int32_t t3 = d[(off + 7)];
        if (((((t0 == 'f') && (t1 == 't')) && (t2 == 'y')) && (t3 == 'p'))) {
            return FormatDetector_MP4;
        }
        if (((((t0 == 'm') && (t1 == 'o')) && (t2 == 'o')) && (t3 == 'v'))) {
            return FormatDetector_MP4;
        }
        if (((((t0 == 'm') && (t1 == 'd')) && (t2 == 'a')) && (t3 == 't'))) {
            return FormatDetector_MP4;
        }
        if (((((t0 == 'w') && (t1 == 'i')) && (t2 == 'd')) && (t3 == 'e'))) {
            return FormatDetector_MP4;
        }
        }
    }
    return FormatDetector_UNKNOWN;
}

/* completo: 0 TODO */
bool FormatDetector_hasActl(int8_t * d, int32_t off, int32_t len) {
    int64_t pos = (off + 8LL);
    int64_t end = (off + ((int64_t)(len)));
    while (((pos + 8) <= end)) {
        {
        int32_t p = ((int32_t)(pos));
        int64_t chunkLen = (((((d[p] & 0xFF) << 24) | ((d[(p + 1)] & 0xFF) << 16)) | ((d[(p + 2)] & 0xFF) << 8)) | (d[(p + 3)] & 0xFF));
        uint16_t c1 = ((uint16_t)((d[(p + 4)] & 0xFF)));
        uint16_t c2 = ((uint16_t)((d[(p + 5)] & 0xFF)));
        uint16_t c3 = ((uint16_t)((d[(p + 6)] & 0xFF)));
        uint16_t c4 = ((uint16_t)((d[(p + 7)] & 0xFF)));
        if (((((c1 == 'a') && (c2 == 'c')) && (c3 == 'T')) && (c4 == 'L'))) {
            return true;
        }
        if (((((c1 == 'I') && (c2 == 'D')) && (c3 == 'A')) && (c4 == 'T'))) {
            return false;
        }
        (pos += (12 + chunkLen));
        }
    }
    return false;
}

/* completo: 0 TODO */
bool FormatDetector_isVideo__0(int32_t kind) {
    return ((kind == FormatDetector_MP4) || (kind == FormatDetector_WEBM));
}

/* completo: 0 TODO */
bool FormatDetector_isVideo__1(int8_t * d) {
    return FormatDetector_isVideo__0(FormatDetector_detect__0(d));
}

/* completo: 0 TODO */
bool FormatDetector_isStaticImage(int32_t kind) {
    return (((kind == FormatDetector_PNG) || (kind == FormatDetector_JPEG)) || (kind == FormatDetector_WEBP));
}

/* completo: 0 TODO */
bool FormatDetector_isAnimatedImage(int32_t kind) {
    return ((kind == FormatDetector_GIF) || (kind == FormatDetector_APNG));
}

/* completo: 0 TODO */
bool FormatDetector_isTexture__0(int32_t kind) {
    return (kind != FormatDetector_UNKNOWN);
}

/* completo: 0 TODO */
bool FormatDetector_isTexture__1(int8_t * d) {
    return FormatDetector_isTexture__0(FormatDetector_detect__0(d));
}

/* completo: 0 TODO */
bool FormatDetector_isTexture__2(int8_t * d, int32_t off, int32_t len) {
    return FormatDetector_isTexture__0(FormatDetector_detect__1(d, off, len));
}

/* completo: 0 TODO */
bool FormatDetector_isGIF(int8_t * d) {
    return (FormatDetector_detect__0(d) == FormatDetector_GIF);
}

/* completo: 0 TODO */
bool FormatDetector_isAPNG(int8_t * d) {
    return (FormatDetector_detect__0(d) == FormatDetector_APNG);
}

/* completo: 0 TODO */
const char * FormatDetector_extension(int32_t kind) {
    switch (kind) {
    case 1:
    case 2:
        return ".png";
    case 3:
        return ".jpg";
    case 4:
        return ".gif";
    case 5:
        return ".webp";
    case 6:
        return ".mp4";
    case 7:
        return ".webm";
    default:
        return ".bin";
    }
}

/* completo: 0 TODO */
const char * FormatDetector_name(int32_t kind) {
    switch (kind) {
    case 1:
        return "png";
    case 2:
        return "apng";
    case 3:
        return "jpg";
    case 4:
        return "gif";
    case 5:
        return "webp";
    case 6:
        return "mp4";
    case 7:
        return "webm";
    default:
        return "";
    }
}

void FormatDetector__clinit(void) {
    FormatDetector_UNKNOWN = 0;
    FormatDetector_PNG = 1;
    FormatDetector_APNG = 2;
    FormatDetector_JPEG = 3;
    FormatDetector_GIF = 4;
    FormatDetector_WEBP = 5;
    FormatDetector_MP4 = 6;
    FormatDetector_WEBM = 7;
}

