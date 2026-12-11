/* j2c v4: BinBuilder */
#include "j2c_all.h"

const char * BinBuilder_QUOTED_TEXT;
void BinBuilder___init(BinBuilder *self) {
    if (!self) return;
}

BinBuilder *BinBuilder_new(void) {
    BinBuilder *self = (BinBuilder *)J2C_OBJECT_CALLOC(1, sizeof(BinBuilder));
    if (!self) return NULL;
    self->__cls = BinBuilder_CLSID;
    BinBuilder___init(self);
    return self;
}

/* completo: 0 TODO */
int8_t * BinBuilder_build__0(File * txtFile) {
    return BinBuilder_build__1(txtFile, NULL);
}

/* completo: 0 TODO */
int8_t * BinBuilder_build__1(File * txtFile, ErrorReporter * reporter) {
    return BinBuilder_build__3(BinBuilder_readFileToString(File_getAbsolutePath(txtFile)), reporter);
}

/* completo: 0 TODO */
int8_t * BinBuilder_build__2(const char * content) {
    return BinBuilder_build__3(content, ((ErrorReporter *)(NULL)));
}

/* completo: 0 TODO */
int8_t * BinBuilder_build__3(const char * content, ErrorReporter * reporter) {
    Matcher * mCount = Pattern_matcher(Pattern_compile("\\$COUNT:\\s*(\\d+)"), content);
    if ((!Matcher_find(mCount))) {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_Exception, (const char *)("Tag $COUNT não encontrada."))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
    }
    int32_t count = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
    ByteArrayOutputStream * headerTable = ByteArrayOutputStream_new();
    ByteArrayOutputStream * dataBody = ByteArrayOutputStream_new();
    int32_t currentDataOffset = (2 + (count * 8));
    for (int32_t i = 0; (i < count); (i++)) {
        {
        const char * hdatKey = J2C_concat(J2C_concat("$HDAT_", Str_valueOfI((int32_t)(i))), ":");
        const char * hdatBlock = BinBuilder_getBalancedBlock(content, hdatKey);
        int32_t col = 0;
        int32_t row = 0;
        int8_t * blockData = J2C_NEWARR(int8_t, 0);
        if ((hdatBlock != NULL)) {
            {
            (col = ((int32_t)(BinBuilder_extractVal(hdatBlock, "\\$COL:\\s*(\\d+)"))));
            (row = ((int32_t)(BinBuilder_extractVal(hdatBlock, "\\$ROW:\\s*(\\d+)"))));
            (blockData = BinBuilder_buildInnerBlock(hdatBlock, col, row, reporter));
            }
        }
        BinBuilder_writeIntLE(headerTable, currentDataOffset);
        BinBuilder_writeShortLE(headerTable, col);
        BinBuilder_writeShortLE(headerTable, row);
        ByteArrayOutputStream_writeArray(dataBody, blockData);
        (currentDataOffset += J2C_ALEN(blockData));
        }
    }
    ByteArrayOutputStream * finalBin = ByteArrayOutputStream_new();
    BinBuilder_writeShortLE(finalBin, count);
    ByteArrayOutputStream_writeArray(finalBin, ByteArrayOutputStream_toByteArray(headerTable));
    ByteArrayOutputStream_writeArray(finalBin, ByteArrayOutputStream_toByteArray(dataBody));
    return ByteArrayOutputStream_toByteArray(finalBin);
}

/* completo: 0 TODO */
const char * BinBuilder_readFileToString(const char * path) {
    return BinBuilder_readText(path);
}

/* completo: 0 TODO */
const char * BinBuilder_readText(const char * path) {
    File * file = File_new(path);
    if ((!File_exists(file))) {
        return "";
    }
    J2CSB * sb = J2CSB_new();
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        BufferedReader * br = BufferedReader_new(InputStreamReader_new(FileInputStream_new(file), "UTF-8"));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(br)) != NULL)) {
            {
            J2CSB_append(J2CSB_append(sb, line), "\n");
            }
        }
        BufferedReader_close(br);
    }
    return J2CSB_str(sb);
}

/* completo: 0 TODO */
int8_t * BinBuilder_buildHdatBlock(const char * hdatBlock, int32_t xsize, int32_t ysize) {
    return BinBuilder_buildInnerBlock(hdatBlock, xsize, ysize, NULL);
}

/* parcial: 2 TODO */
int8_t * BinBuilder_buildInnerBlock(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int8_t * result;
    if (((result = hdatChar_processBuild(block, xsize, ysize, reporter)) != NULL)) {
        return result;
    }
    if (((result = hdatGD_processBuild(block, xsize, ysize, reporter)) != NULL)) {
        return result;
    }
    if (((result = hdatBack_processBuild(block, xsize, ysize, reporter)) != NULL)) {
        return result;
    }
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    if (Str_contains(block, "$TXT:")) {
        {
        Matcher * m = Pattern_matcher(Pattern_compile(J2C_concat("\\$T_\\d+:\\s*(SJIS)?", BinBuilder_QUOTED_TEXT)), block);
        int32_t linhas = 0;
        Charset * sjis = NULL;
        while (Matcher_find(m)) {
            {
            Charset * cs = NULL; /* BinBuilder_encodeText usa UTF-8 para bytes sem prefixo SJIS. */
            if ((Matcher_group(m, 1) != NULL)) {
                {
                if ((sjis == NULL)) {
                    (sjis = BinExtractor_shiftJis());
                }
                if ((sjis == NULL)) {
                    if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IOException, (const char *)("Shift_JIS não existe nesta plataforma ($T_ com SJIS\"\")"))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
                }
                (cs = sjis);
                }
            }
            int8_t * b = BinBuilder_encodeText(Matcher_group(m, 2), cs);
            BinBuilder_writeShortBE(baos, J2C_ALEN(b));
            ByteArrayOutputStream_writeArray(baos, b);
            (linhas++);
            }
        }
        for (; (linhas < ysize); (linhas++)) {
            BinBuilder_writeShortBE(baos, 0);
        }
        return ByteArrayOutputStream_toByteArray(baos);
        }
    }
    if (Str_contains(block, "$DEF_BACKGROUND")) {
        {
        Matcher * m = Pattern_matcher(Pattern_compile("\\$DEF_BACKGROUND:(\\d+)"), block);
        if (Matcher_find(m)) {
            ByteArrayOutputStream_writeByte(baos, (((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))) & 0xFF));
        }
        return ByteArrayOutputStream_toByteArray(baos);
        }
    }
    if ((Str_contains(block, "$RAW:B[") && Str_contains(block, "&"))) {
        {
        int32_t start = Str_indexOf(block, "[");
        int32_t end = Str_lastIndexOf(block, "]");
        if (((start != (-1)) && (end > start))) {
            {
            Matcher * m = Pattern_matcher(Pattern_compile("&([0-9A-Fa-f]{2})"), Str_sub2(block, start, end));
            while (Matcher_find(m)) {
                ByteArrayOutputStream_writeByte(baos, ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(16)))));
            }
            }
        }
        return ByteArrayOutputStream_toByteArray(baos);
        }
    }
    return J2C_NEWARR(int8_t, 0);
}

/* completo: 0 TODO */
void BinBuilder_writeShortLE(ByteArrayOutputStream * os, int32_t v) {
    ByteArrayOutputStream_writeArray(os, J2C_ARRLIT(int8_t, 2, ((int8_t)(v & 0xFF)), ((int8_t)((v >> 8) & 0xFF))));
}

/* completo: 0 TODO */
void BinBuilder_writeIntLE(ByteArrayOutputStream * os, int32_t v) {
    ByteArrayOutputStream_writeArray(os, J2C_ARRLIT(int8_t, 4, ((int8_t)(v & 0xFF)), ((int8_t)((v >> 8) & 0xFF)), ((int8_t)((v >> 16) & 0xFF)), ((int8_t)((v >> 24) & 0xFF))));
}

/* completo: 0 TODO */
void BinBuilder_writeShortBE(ByteArrayOutputStream * os, int32_t v) {
    ByteArrayOutputStream_writeArray(os, J2C_ARRLIT(int8_t, 2, ((int8_t)((v >> 8) & 0xFF)), ((int8_t)(v & 0xFF))));
}

/* completo: 0 TODO */
const char * BinBuilder_unescapeText(const char * s) {
    if ((Str_indexOfC(s, '\\') < 0)) {
        return s;
    }
    J2CSB * sb = J2CSB_new();
    for (int32_t i = 0; (i < Str_len(s)); (i++)) {
        {
        uint16_t c = Str_charAt(s, i);
        if (((c == '\\') && ((i + 1) < Str_len(s)))) {
            {
            uint16_t n = Str_charAt(s, (i + 1));
            if ((n == 'n')) {
                {
                J2CSB_appendC(sb, '\n');
                (i++);
                continue;
                }
            }
            if ((n == 'r')) {
                {
                J2CSB_appendC(sb, '\r');
                (i++);
                continue;
                }
            }
            if (((n == '"') || (n == '\\'))) {
                {
                J2CSB_appendC(sb, n);
                (i++);
                continue;
                }
            }
            }
        }
        J2CSB_appendC(sb, c);
        }
    }
    return J2CSB_str(sb);
}

/* completo: 0 TODO */
int8_t * BinBuilder_encodeText(const char * s, Charset * cs) {
    /* Trabalha em BYTES: no runtime C a string ja e UTF-8, Str_charAt devolve um byte e J2CSB_appendC recodificaria cada byte >= 0x80
       (texto nao-ASCII saia corrompido). cs != NULL = SJIS: o trecho de texto (UTF-8) vira Shift_JIS; \xHH entra cru; sem cs fica UTF-8. */
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    int32_t n = Str_len(s), pl = 0;
    char * pend = (char *)malloc((size_t)n + 1);
    for (int32_t i = 0; (i < n); (i++)) {
        uint8_t c = (uint8_t)s[i];
        if (((c == '\\') && ((i + 1) < n))) {
            uint8_t nx = (uint8_t)s[i + 1];
            if ((nx == 'x') && ((i + 3) < n) && BinBuilder_isHex((uint16_t)(uint8_t)s[i + 2]) && BinBuilder_isHex((uint16_t)(uint8_t)s[i + 3])) {
                if (pl > 0) {
                    pend[pl] = 0;
                    if (cs != NULL) { int8_t * e = J2C_sjisFromUtf8(pend); ByteArrayOutputStream_write(out, e, 0, J2C_ALEN(e)); }
                    else { ByteArrayOutputStream_write(out, (const int8_t *)pend, 0, pl); }
                    pl = 0;
                }
                int32_t v = 0;
                for (int32_t k = 2; k <= 3; k++) { uint8_t h = (uint8_t)s[i + k]; v = (v << 4) | (h <= '9' ? h - '0' : (h | 0x20) - 'a' + 10); }
                ByteArrayOutputStream_writeByte(out, v);
                i += 3;
                continue;
            }
            if (nx == 'n') { pend[pl++] = '\n'; i++; continue; }
            if (nx == 'r') { pend[pl++] = '\r'; i++; continue; }
            if (nx == '"' || nx == '\\') { pend[pl++] = (char)nx; i++; continue; }
        }
        pend[pl++] = (char)c;
    }
    if (pl > 0) {
        pend[pl] = 0;
        if (cs != NULL) { int8_t * e = J2C_sjisFromUtf8(pend); ByteArrayOutputStream_write(out, e, 0, J2C_ALEN(e)); }
        else { ByteArrayOutputStream_write(out, (const int8_t *)pend, 0, pl); }
    }
    free(pend);
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
bool BinBuilder_isHex(uint16_t c) {
    return ((((c >= '0') && (c <= '9')) || ((c >= 'a') && (c <= 'f'))) || ((c >= 'A') && (c <= 'F')));
}

/* completo: 0 TODO */
const char * BinBuilder_getBalancedBlock(const char * text, const char * startMarker) {
    int32_t startIndex = Str_indexOf(text, startMarker);
    if ((startIndex == (-1))) {
        return NULL;
    }
    int32_t braceStart = Str_indexOfFrom(text, "{", startIndex);
    if ((braceStart == (-1))) {
        return NULL;
    }
    int32_t depth = 0;
    bool inQuote = false;
    for (int32_t i = braceStart; (i < Str_len(text)); (i++)) {
        {
        uint16_t c = Str_charAt(text, i);
        if (inQuote) {
            {
            if ((c == '\\')) {
                (i++);
            } else if ((c == '"')) {
                (inQuote = false);
            }
            continue;
            }
        }
        if ((((c == '/') && ((i + 1) < Str_len(text))) && (Str_charAt(text, (i + 1)) == '/'))) {
            {
            int32_t eol = Str_indexOfCharFrom(text, '\n', i);
            if ((eol < 0)) {
                break;
            }
            (i = eol);
            continue;
            }
        }
        if ((c == '"')) {
            (inQuote = true);
        } else if ((c == '{')) {
            (depth++);
        } else if ((c == '}')) {
            {
            (depth--);
            if ((depth == 0)) {
                return Str_sub2(text, startIndex, (i + 1));
            }
            }
        }
        }
    }
    return NULL;
}

/* completo: 0 TODO */
int64_t BinBuilder_extractVal(const char * src, const char * regex) {
    Matcher * m = Pattern_matcher(Pattern_compile(regex), src);
    return (Matcher_find(m) ? ((int64_t)(J2C_parseLong((const char *)(Matcher_group(m, 1))))) : 0);
}

void BinBuilder__clinit(void) {
    BinBuilder_QUOTED_TEXT = "\"([^\"\\\\]*+(?:\\\\.[^\"\\\\]*+)*+)\"\\s*,";
}

