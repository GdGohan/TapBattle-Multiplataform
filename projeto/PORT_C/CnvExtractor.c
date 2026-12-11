/* j2c v4: CnvExtractor */
#include "j2c_all.h"

void CnvExtractor___init(CnvExtractor *self) {
    if (!self) return;
}

CnvExtractor *CnvExtractor_new(void) {
    CnvExtractor *self = (CnvExtractor *)J2C_OBJECT_CALLOC(1, sizeof(CnvExtractor));
    if (!self) return NULL;
    self->__cls = CnvExtractor_CLSID;
    CnvExtractor___init(self);
    return self;
}

/* completo: 0 TODO */
void CnvExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, int32_t cnvType, File * outDir) {
    bool isChar = Str_matches(pacName, "char\\d{2}\\.pac");
    File * outFile = File_new2(outDir, J2C_concat(index, ".cnv.txt"));
    int8_t * segment = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, segment, 0, dataSize, sizeof(*(segment)));
    if (((J2C_ALEN(segment) % 9) != 0)) {
        {
        File * raw = File_new2(outDir, J2C_concat(index, ".cnv"));
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        {
            FileOutputStream * out = FileOutputStream_new(raw);
            OutputStream_writeArray(((OutputStream *)(out)), segment);
            FileOutputStream_close(out);
        }
        return;
        }
    }
    CnvExtractor_extract(segment, outFile, isChar);
}

/* corrigido: grava o .cnv.txt direto no arquivo (BufferedWriter_newFile), como o Java */
void CnvExtractor_extract(int8_t * segment, File * outFile, bool isChar) {
    int32_t total = (J2C_ALEN(segment) / 9);
    BufferedWriter * writer = BufferedWriter_newFile(outFile);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    BufferedWriter_write(writer, "CNV_TXT_ {\n");
    for (int32_t idx = 0; (idx < total); (idx++)) {
        {
        int32_t base = (idx * 9);
        int32_t src = (segment[base] & 0xFF);
        int32_t x = CnvExtractor_readShortBE(segment, (base + 1));
        int32_t y = CnvExtractor_readShortBE(segment, (base + 3));
        int32_t w = CnvExtractor_readShortBE(segment, (base + 5));
        int32_t h = CnvExtractor_readShortBE(segment, (base + 7));
        if (isChar) {
            {
            (x <<= 1);
            (y <<= 1);
            (w <<= 1);
            (h <<= 1);
            }
        }
        BufferedWriter_write(writer, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("   $SPR_", Str_valueOfI((int32_t)(idx))), ":{"), "$src:"), Str_valueOfI((int32_t)(src))), ", $x:"), Str_valueOfI((int32_t)(x))), ", $y:"), Str_valueOfI((int32_t)(y))), ", $w:"), Str_valueOfI((int32_t)(w))), ", $h:"), Str_valueOfI((int32_t)(h))), "},\n"));
        }
    }
    BufferedWriter_write(writer, "}\n");
    BufferedWriter_close(writer);
}

/* completo: 0 TODO */
int32_t CnvExtractor_readShortBE(int8_t * b, int32_t pos) {
    return ((int16_t)((((b[pos] & 0xFF) << 8) | (b[(pos + 1)] & 0xFF))));
}

