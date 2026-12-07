/* j2c v4: SprBuilder_2 */
#include "j2c_all.h"

int32_t SprBuilder_2_IO_BUFFER;
Pattern * SprBuilder_2_COUNT_P;
Pattern * SprBuilder_2_PSZ_P;
Pattern * SprBuilder_2_PCO_P;
Pattern * SprBuilder_2_SSZ_P;
Pattern * SprBuilder_2_SCO_P;
Pattern * SprBuilder_2_FCO_P;
Pattern * SprBuilder_2_LP_P;
Pattern * SprBuilder_2_TP_P;
Pattern * SprBuilder_2_IMG_P;
Pattern * SprBuilder_2_VT_P;
Pattern * SprBuilder_2_UV_P;
Pattern * SprBuilder_2_A_P;
Pattern * SprBuilder_2_M_P;
void SprBuilder_2___init(SprBuilder_2 *self) {
    if (!self) return;
}

SprBuilder_2 *SprBuilder_2_new(void) {
    SprBuilder_2 *self = (SprBuilder_2 *)J2C_OBJECT_CALLOC(1, sizeof(SprBuilder_2));
    if (!self) return NULL;
    self->__cls = SprBuilder_2_CLSID;
    SprBuilder_2___init(self);
    return self;
}

/* completo: 0 TODO */
void SprBuilder_2_build(File * sprDir) {
    if (((sprDir == NULL) || (!File_isDirectory(sprDir)))) {
        return;
    }
    File * * files = File_listFilesFiltered(sprDir, SprBuilder_2_anon1_new());
    if (((files == NULL) || (J2C_ALEN(files) == 0))) {
        return;
    }
    J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)SprBuilder_2_anon2_compare, (void *)SprBuilder_2_anon2_new(), J2C_K_STR);
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * txt = files[j2c_iNone];
        {
        int8_t * bin = SprBuilder_2_buildBinFromText__0(txt);
        File * out = File_new2(sprDir, SprBuilder_2_stripTxt(File_getName(txt)));
        SprBuilder_2_writeFile(out, bin);
        }
    }
}

/* completo: 0 TODO */
int8_t * SprBuilder_2_buildBinFromText__0(File * txtFile) {
    return SprBuilder_2_buildBinFromText__0(FileInputStream_new(txtFile));
}

/* completo: 0 TODO */
int8_t * SprBuilder_2_buildBinFromText__1(InputStream * in) {
    BufferedReader * br = BufferedReader_newReader(InputStreamReader_new(in, "UTF-8"), SprBuilder_2_IO_BUFFER);
    ByteArrayOutputStream * moviesData = ByteArrayOutputStream_new();
    J2CList * offsets = J2CList_new();
    J2CList * sizes = J2CList_new();
    int32_t movieCount = 0;
    int32_t currentPsz = 0;
    ByteArrayOutputStream * current = NULL;
    const char * line = NULL;
    while (((line = BufferedReader_readLine(br)) != NULL)) {
        {
        (line = Str_trim(line));
        if (Str_isEmpty(line)) {
            continue;
        }
        if (Str_contains(line, "$COUNT:")) {
            {
            (movieCount = SprBuilder_2_extractInt(line, SprBuilder_2_COUNT_P));
            continue;
            }
        }
        if (Str_contains(line, "$INFO:")) {
            {
            if ((current != NULL)) {
                SprBuilder_2_finalizeMovie(current, moviesData, sizes);
            }
            J2CList_add(offsets, J2C_box(ByteArrayOutputStream_size(moviesData)));
            (current = ByteArrayOutputStream_new());
            (currentPsz = SprBuilder_2_extractInt(line, SprBuilder_2_PSZ_P));
            SprBuilder_2_writeShortLE(current, currentPsz);
            SprBuilder_2_writeShortLE(current, SprBuilder_2_extractInt(line, SprBuilder_2_PCO_P));
            SprBuilder_2_writeShortLE(current, SprBuilder_2_extractInt(line, SprBuilder_2_SSZ_P));
            SprBuilder_2_writeShortLE(current, SprBuilder_2_extractInt(line, SprBuilder_2_SCO_P));
            SprBuilder_2_writeShortLE(current, SprBuilder_2_extractInt(line, SprBuilder_2_FCO_P));
            SprBuilder_2_writeShortLE(current, SprBuilder_2_extractInt(line, SprBuilder_2_LP_P));
            SprBuilder_2_writeIntLE(current, SprBuilder_2_extractInt(line, SprBuilder_2_TP_P));
            continue;
            }
        }
        if ((Str_contains(line, "$OBJ_") && (current != NULL))) {
            {
            int32_t start = ByteArrayOutputStream_size(current);
            int32_t img = SprBuilder_2_extractInt(line, SprBuilder_2_IMG_P);
            SprBuilder_2_writeShortLE(current, img);
            if ((img != (-1))) {
                {
                SprBuilder_2_writeQuad(current, SprBuilder_2_extract(line, SprBuilder_2_VT_P));
                SprBuilder_2_writeQuad(current, SprBuilder_2_extract(line, SprBuilder_2_UV_P));
                ByteArrayOutputStream_writeArray(current, (SprBuilder_2_extractInt(line, SprBuilder_2_A_P) & 0xFF));
                ByteArrayOutputStream_writeArray(current, (SprBuilder_2_extractInt(line, SprBuilder_2_M_P) & 0xFF));
                }
            }
            while (((ByteArrayOutputStream_size(current) - start) < currentPsz)) {
                {
                ByteArrayOutputStream_writeArray(current, 0);
                }
            }
            }
        }
        }
    }
    if ((current != NULL)) {
        SprBuilder_2_finalizeMovie(current, moviesData, sizes);
    }
    BufferedReader_close(br);
    return SprBuilder_2_finalizeBin(movieCount, offsets, sizes, moviesData);
}

/* completo: 0 TODO */
void SprBuilder_2_writeQuad(ByteArrayOutputStream * out, const char * data) {
    const char * * v = Str_split(data, ",");
    if ((J2C_ALEN(v) == 4)) {
        {
        int32_t x = SprBuilder_2_i(v[0]);
        int32_t y = SprBuilder_2_i(v[1]);
        int32_t w = SprBuilder_2_i(v[2]);
        int32_t h = SprBuilder_2_i(v[3]);
        SprBuilder_2_writeShortLE(out, x);
        SprBuilder_2_writeShortLE(out, y);
        SprBuilder_2_writeShortLE(out, x);
        SprBuilder_2_writeShortLE(out, (y + h));
        SprBuilder_2_writeShortLE(out, (x + w));
        SprBuilder_2_writeShortLE(out, (y + h));
        SprBuilder_2_writeShortLE(out, (x + w));
        SprBuilder_2_writeShortLE(out, y);
        }
    } else {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(v); j2c_iNone++) {
            const char * s = v[j2c_iNone];
            SprBuilder_2_writeShortLE(out, SprBuilder_2_i(s));
        }
        }
    }
}

/* completo: 0 TODO */
int32_t SprBuilder_2_i(const char * s) {
    return ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(s)), (int32_t)(10))));
}

/* completo: 0 TODO */
void SprBuilder_2_finalizeMovie(ByteArrayOutputStream * m, ByteArrayOutputStream * all, J2CList * sizes) {
    int8_t * d = ByteArrayOutputStream_toByteArray(m);
    J2CList_add(sizes, J2C_box(J2C_ALEN(d)));
    ByteArrayOutputStream_writeArray(all, d);
}

/* completo: 0 TODO */
int8_t * SprBuilder_2_finalizeBin(int32_t count, J2CList * offs, J2CList * szs, ByteArrayOutputStream * data) {
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    SprBuilder_2_writeShortLE(out, count);
    for (int32_t i = 0; (i < count); (i++)) {
        {
        SprBuilder_2_writeIntLE(out, J2C_unboxi(J2CList_get(offs, i)));
        SprBuilder_2_writeIntLE(out, J2C_unboxi(J2CList_get(szs, i)));
        }
    }
    ByteArrayOutputStream_writeArray(out, ByteArrayOutputStream_toByteArray(data));
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
int32_t SprBuilder_2_extractInt(const char * src, Pattern * p) {
    Matcher * m = Pattern_matcher(p, src);
    return (Matcher_find(m) ? ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))) : 0);
}

/* completo: 0 TODO */
const char * SprBuilder_2_extract(const char * src, Pattern * p) {
    Matcher * m = Pattern_matcher(p, src);
    return (Matcher_find(m) ? Matcher_group(m, 1) : "");
}

/* completo: 0 TODO */
const char * SprBuilder_2_stripTxt(const char * name) {
    int32_t i = Str_lastIndexOf(name, ".txt");
    return ((i > 0) ? Str_sub2(name, 0, i) : name);
}

/* completo: 0 TODO */
void SprBuilder_2_writeFile(File * f, int8_t * data) {
    FileOutputStream * out = FileOutputStream_new(f);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    OutputStream_writeArray(((OutputStream *)(out)), data);
    FileOutputStream_close(out);
}

/* completo: 0 TODO */
void SprBuilder_2_writeShortLE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (v & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
}

/* completo: 0 TODO */
void SprBuilder_2_writeIntLE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (v & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (16)) & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (24)) & 0xFF));
}

void SprBuilder_2__clinit(void) {
    SprBuilder_2_IO_BUFFER = ((2 * 1024) * 1024);
    SprBuilder_2_COUNT_P = Pattern_compile("\\$COUNT:\\s*(\\d+)");
    SprBuilder_2_PSZ_P = Pattern_compile("\\$PSZ:\\s*(\\d+)");
    SprBuilder_2_PCO_P = Pattern_compile("\\$PCO:\\s*(\\d+)");
    SprBuilder_2_SSZ_P = Pattern_compile("\\$SSZ:\\s*(\\d+)");
    SprBuilder_2_SCO_P = Pattern_compile("\\$SCO:\\s*(\\d+)");
    SprBuilder_2_FCO_P = Pattern_compile("\\$FCO:\\s*(\\d+)");
    SprBuilder_2_LP_P = Pattern_compile("\\$LP:\\s*(\\d+)");
    SprBuilder_2_TP_P = Pattern_compile("\\$TP:\\s*(\\d+)");
    SprBuilder_2_IMG_P = Pattern_compile("\\$IMG\\s*:\\s*(-?\\d+)");
    SprBuilder_2_VT_P = Pattern_compile("\\$VT\\s*:\\s*\\[([^\\]]+)]");
    SprBuilder_2_UV_P = Pattern_compile("\\$UV\\s*:\\s*\\[([^\\]]+)]");
    SprBuilder_2_A_P = Pattern_compile("\\$A\\s*:\\s*(\\d+)");
    SprBuilder_2_M_P = Pattern_compile("\\$M\\s*:\\s*(\\d+)");
}

