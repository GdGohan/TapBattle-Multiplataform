/* j2c v4: GdtExtractor */
#include "j2c_all.h"

void GdtExtractor___init(GdtExtractor *self) {
    if (!self) return;
}

GdtExtractor *GdtExtractor_new(void) {
    GdtExtractor *self = (GdtExtractor *)J2C_OBJECT_CALLOC(1, sizeof(GdtExtractor));
    if (!self) return NULL;
    self->__cls = GdtExtractor_CLSID;
    GdtExtractor___init(self);
    return self;
}

/* completo: escreve a representação textual GDT em UTF-8 via OutputStream C. */
void GdtExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {
    int8_t * data = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, data, 0, dataSize, sizeof(*(data)));
    const char * dump = GdtExtractor_extractGdtStream(data);
    if ((!File_exists(outDir))) {
        File_mkdirs(outDir);
    }
    File * out = File_new2(outDir, J2C_concat(index, ".gdt.txt"));
    FileOutputStream * os = FileOutputStream_new(out);
    OutputStream_writeArray(((OutputStream *)(os)), Str_getBytes(dump));
    OutputStream_close(((OutputStream *)(os)));
}

/* completo: monta texto GDT sem os TODOs de int.append gerados pelo J2C. */
const char * GdtExtractor_extractGdtStream(int8_t * data) {
    J2CSB * out = J2CSB_new();
    if ((J2C_ALEN(data) < 8)) {
        return "INVALID_GDT\n";
    }
    const char * magic = Str_fromBytesRange(data, 0, 7);
    if ((!Str_eq(magic, "gdt1.00"))) {
        return "INVALID_GDT\n";
    }
    J2CSB_append(out, "GDT_STREAM_ {\n");
    int32_t pos = 8;
    int32_t rec = 0;
    while ((pos < J2C_ALEN(data))) {
        {
        J2CSB_append(J2CSB_appendI(J2CSB_append(out, "   $BLK_"), (rec++)), ": ");
        int32_t strLen = GdtExtractor_detectSJISString(data, pos);
        if ((strLen > 0)) {
            {
            const char * s = J2C_sjisToUtf8(data, pos, strLen);   /* Java: new String(data, pos, len, "Shift_JIS") */
            (s = GdtExtractor_escape(s));
            J2CSB_append(J2CSB_append(J2CSB_append(out, "{ $STR:\""), s), "\" },\n");
            (pos += strLen);
            continue;
            }
        }
        int32_t dump = J2C_minI(16, (J2C_ALEN(data) - pos));
        J2CSB_append(out, "{ $RAW:B[");
        for (int32_t i = 0; (i < dump); (i++)) {
            {
            J2CSB_append(J2CSB_append(J2CSB_append(out, "&"), Str_format("%02X", (int64_t)((data[(pos + i)] & 0xFF)))), ",");
            }
        }
        J2CSB_append(out, "] },\n");
        (pos += dump);
        }
    }
    J2CSB_append(out, "}\n");
    return J2CSB_str(out);
}

/* completo: 0 TODO */
int32_t GdtExtractor_readU16LE(int8_t * b, int32_t p) {
    return ((b[p] & 0xFF) | ((b[(p + 1)] & 0xFF) << 8));
}

/* parcial: 2 TODO */
const char * GdtExtractor_decodeSJIS(int8_t * data, int32_t pos, int32_t len) {
    return J2C_sjisToUtf8(data, pos, len);   /* Java: new String(data, pos, len, "Shift_JIS") */
}

/* completo: 0 TODO */
int32_t GdtExtractor_detectSJISString(int8_t * data, int32_t pos) {
    int32_t p = pos;
    int32_t max = J2C_minI(J2C_ALEN(data), (pos + 256));
    while (((p + 1) < max)) {
        {
        int32_t b1 = (data[p] & 0xFF);
        int32_t b2 = (data[(p + 1)] & 0xFF);
        if (((b1 >= 0x20) && (b1 <= 0x7E))) {
            {
            (p++);
            continue;
            }
        }
        if ((((b1 >= 0x81) && (b1 <= 0x9F)) || ((b1 >= 0xE0) && (b1 <= 0xEF)))) {
            {
            if ((((b2 >= 0x40) && (b2 <= 0xFC)) && (b2 != 0x7F))) {
                {
                (p += 2);
                continue;
                }
            }
            }
        }
        break;
        }
    }
    int32_t len = (p - pos);
    return ((len >= 4) ? len : 0);
}

/* completo: 0 TODO */
const char * GdtExtractor_escape(const char * s) {
    return Str_replace(Str_replace(Str_replace(Str_replace(s, "\\", "\\\\"), "\"", "\\\""), "\n", "\\n"), "\r", "\\r");
}

