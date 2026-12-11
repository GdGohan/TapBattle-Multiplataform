/* j2c v4: BinExtractor */
#include "j2c_all.h"

const char * * BinExtractor_SKIP_HDATS;
const char * * BinExtractor_HEX_TABLE;
void BinExtractor___init(BinExtractor *self) {
    if (!self) return;
}

BinExtractor *BinExtractor_new(void) {
    BinExtractor *self = (BinExtractor *)J2C_OBJECT_CALLOC(1, sizeof(BinExtractor));
    if (!self) return NULL;
    self->__cls = BinExtractor_CLSID;
    BinExtractor___init(self);
    return self;
}

/* parcial: 0 TODO */
void BinExtractor_process(const char * pacName, const char * fileName, int8_t * src, int32_t dataPos, int32_t dataSize, int32_t cnvType, File * outDir) {
    int32_t pastaFixa = (-1);
    const char * name = Str_toLower(pacName);
    if (Str_eq(name, "gamedata.pac")) {
        (pastaFixa = 0);
    } else if (Str_eq(name, "text00.pac")) {
        (pastaFixa = 3);
    } else if (Str_matches(name, "char\\d{2}\\.pac")) {
        (pastaFixa = 4);
    } else if (Str_matches(name, "card\\d{3}\\.pac")) {
        (pastaFixa = 5);
    } else if (Str_matches(name, "back\\d{2}\\.pac")) {
        (pastaFixa = 6);
    }
    int8_t * data = J2C_NEWARR(int8_t, dataSize);
    J2C_arraycopy(src, dataPos, data, 0, dataSize, sizeof(*(data)));
    if ((J2C_ALEN(data) < 2)) {
        return;
    }
    int32_t count = ((data[0] & 0xFF) | ((data[1] & 0xFF) << 8));
    if ((((count * 8) + 2) > J2C_ALEN(data))) {
        {
        (count = ((J2C_ALEN(data) - 2) / 8));
        }
    }
    int32_t * offsets = J2C_NEWARR(int32_t, (count + 1));
    int32_t * cols = J2C_NEWARR(int32_t, count);
    int32_t * rows = J2C_NEWARR(int32_t, count);
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t p = (2 + (i * 8));
        (offsets[i] = ((((data[p] & 0xFF) | ((data[(p + 1)] & 0xFF) << 8)) | ((data[(p + 2)] & 0xFF) << 16)) | ((data[(p + 3)] & 0xFF) << 24)));
        (cols[i] = ((data[(p + 4)] & 0xFF) | ((data[(p + 5)] & 0xFF) << 8)));
        (rows[i] = ((data[(p + 6)] & 0xFF) | ((data[(p + 7)] & 0xFF) << 8)));
        }
    }
    (offsets[count] = J2C_ALEN(data));
    const char * ext = (((pastaFixa == 0) || (pastaFixa == 3)) ? ".dac.txt" : ".bin.txt");
    File * outFile = File_new2(outDir, J2C_concat(fileName, ext));
    /* Gera o texto detalhado e confere o ARQUIVO INTEIRO compilado de volta
     * (não só bloco a bloco): se a tabela de posições ou algum formato
     * detalhado não reproduzir os bytes exatos, refaz tudo em $RAW, que é
     * sempre identidade. É o que garante que o Dump do gamedata/text00
     * compile e o jogo leia exatamente o mesmo BIN.
     * (j2c ainda não gera BufferedWriter/OutputStreamWriter: escreve direto
     * no arquivo com BufferedWriter_newFile.) */
    const char * text = BinExtractor_buildText(data, count, offsets, cols, rows, pastaFixa, name, false);
    if ((!BinExtractor_roundTrips(text, data))) {
        const char * raw = BinExtractor_buildText(data, count, offsets, cols, rows, pastaFixa, name, true);
        if (BinExtractor_roundTrips(raw, data)) {
            (text = J2C_concat("// O formato detalhado deste BIN não volta byte a byte: gravado só em $RAW.\n", raw));
        } else {
            /* Ultimo recurso (ex.: offsets fora de ordem, ou folga na tabela
             * antes do primeiro bloco, que o formato do Dump nao guarda): ainda
             * e o dado cru. Avisa, porque o build deste Dump vai divergir. */
            fprintf(stderr, "BinExtractor: o BIN de %s (%s) nao volta byte a byte; gravado em $RAW\n", fileName, name);
            (text = raw);
        }
    }
    {
        BufferedWriter * w = BufferedWriter_newFile(outFile);
        BufferedWriter_write(w, text);
        BufferedWriter_flush(w);
        BufferedWriter_close(w);
    }
}

/* parcial: 0 TODO */
bool BinExtractor_roundTrips(const char * text, int8_t * data) {
    /* true se compilar este texto devolve exatamente os mesmos bytes. */
    int8_t * volatile rebuilt;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (rebuilt = BinBuilder_build__2(text));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            (void)j2c_te1;
            return false;
        }
    }
    if ((rebuilt == NULL)) {
        return false;
    }
    return ((J2C_ALEN(rebuilt) == J2C_ALEN(data)) && (memcmp(rebuilt, data, (size_t)J2C_ALEN(data)) == 0));
}

/* parcial: 0 TODO */
const char * BinExtractor_buildText(int8_t * data, int32_t count, int32_t * offsets, int32_t * cols, int32_t * rows, int32_t pastaFixa, const char * name, bool rawOnly) {
    /* O texto sai num arquivo temporário (tmpfile) e volta como string; é o
     * equivalente C do StringWriter do Java, que o runtime ainda não tem. */
    OutputStream mem;
    mem.fp = tmpfile();
    mem.fd = -1;
    if ((mem.fp == NULL)) {
        return "";
    }
    BufferedWriter * w = BufferedWriter_new(&mem);
    BufferedWriter_write(w, J2C_concat(J2C_concat("BIN_CNV_ {$COUNT: ", Str_valueOfI((int32_t)(count))), ",\n"));
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t start = J2C_maxI(0, J2C_minI(offsets[i], J2C_ALEN(data)));
        int32_t end = J2C_maxI(start, J2C_minI(offsets[(i + 1)], J2C_ALEN(data)));
        int32_t size = (end - start);
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("   $HDAT_", Str_valueOfI((int32_t)(i))), ":{$info:{$COL: "), Str_valueOfI((int32_t)(cols[i]))), ", $ROW: "), Str_valueOfI((int32_t)(rows[i]))), ", $SZ: &"), Str_format("%08X", (int64_t)(size))), "},\n"));
        if ((size > 0)) {
            {
            int8_t * block = J2C_NEWARR(int8_t, size);
            J2C_arraycopy(data, start, block, 0, size, sizeof(*(block)));
            if (rawOnly) {
                BinExtractor_writeRaw(w, block, cols[i]);
            } else if (BinExtractor_isSkipped(name, i)) {
                {
                BufferedWriter_write(w, "      // Desligado em BinExtractor.SKIP_HDATS — bytes originais, sem o extractor detalhado.\n");
                BinExtractor_writeRaw(w, block, cols[i]);
                }
            } else {
                {
                BinExtractor_writeVerifiedBlock(w, block, pastaFixa, i, cols[i], rows[i], size);
                }
            }
            }
        } else {
            {
            BufferedWriter_write(w, "      $RAW:null\n");
            }
        }
        BufferedWriter_write(w, "   },\n");
        }
    }
    BufferedWriter_write(w, "}");
    BufferedWriter_flush(w);
    J2CSB * sb = J2CSB_new();
    long size = ftell(mem.fp);
    if ((size > 0)) {
        char * buf = (char *)(malloc((size_t)(size + 1)));
        if ((buf != NULL)) {
            rewind(mem.fp);
            size_t got = fread(buf, 1, (size_t)(size), mem.fp);
            buf[got] = 0;
            J2CSB_append(sb, buf);
            free(buf);
        }
    }
    fclose(mem.fp);
    return J2CSB_str(sb);
}

/* parcial: 2 TODO */
bool BinExtractor_isSkipped(const char * pacName, int32_t hdat) {
    const char * * list = BinExtractor_SKIP_HDATS;
    if (((list == NULL) || (J2C_ALEN(list) == 0))) {
        return false;
    }
    const char * pack = (Str_endsWith(pacName, ".pac") ? Str_sub2(pacName, 0, (Str_len(pacName) - 4)) : pacName);
    const char * kind = Str_replaceAll(pack, "\\d+$", "");
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(list); j2c_iNone++) {
        const char * item = list[j2c_iNone];
        {
        if ((item == NULL)) {
            continue;
        }
        const char * s = Str_toLower(Str_trim(item));
        int32_t c = Str_indexOfC(s, ':');
        if ((c < 0)) {
            continue;
        }
        const char * p = Str_trim(Str_sub2(s, 0, c));
        if (Str_endsWith(p, ".pac")) {
            (p = Str_sub2(p, 0, (Str_len(p) - 4)));
        }
        if (((!Str_eq(p, pack)) && (!Str_eq(p, kind)))) {
            continue;
        }
        const char * h = Str_trim(Str_sub(s, (c + 1)));
        if (Str_eq(h, "*")) {
            return true;
        }
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                int32_t d = Str_indexOfC(h, '-');
                int32_t a = ((int32_t)(J2C_parseIntRadix((const char *)(((d < 0) ? h : Str_sub2(h, 0, d))), (int32_t)(10))));
                int32_t b = ((d < 0) ? a : ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_sub(h, (d + 1)))), (int32_t)(10)))));
                if (((hdat >= a) && (hdat <= b))) {
                    bool j2c_return_2 = true;
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                    void * e = j2c_te1;
                    (void)e;
                }
            }
        }
        }
    }
    return false;
}

/* parcial: 1 TODO */
void BinExtractor_writeVerifiedBlock(BufferedWriter *w, int8_t *data, int32_t pasta, int32_t hdat, int32_t xsize, int32_t ysize, int32_t size) {
    OutputStream mem;
    mem.fp = tmpfile();
    mem.fd = -1;
    if (mem.fp == NULL) {
        BinExtractor_writeRaw(w, data, xsize);
        return;
    }

    BufferedWriter *tmp = BufferedWriter_new(&mem);
    bool wrote = BinExtractor_writeFormatted(tmp, data, pasta, hdat, xsize, ysize);
    BufferedWriter_flush(tmp);
    long n = ftell(mem.fp);
    char *formatted = NULL;
    if (wrote && n >= 0) {
        formatted = (char *)malloc((size_t)n + 1);
        if (formatted != NULL) {
            rewind(mem.fp);
            size_t got = fread(formatted, 1, (size_t)n, mem.fp);
            formatted[got] = '\0';
            if ((long)got != n) {
                free(formatted);
                formatted = NULL;
            }
        }
    }
    fclose(mem.fp);

    if (formatted != NULL) {
        const char *asBlock = J2C_concat(
            J2C_concat(
                J2C_concat(
                    J2C_concat(
                        J2C_concat(
                            J2C_concat(
                                J2C_concat(
                                    J2C_concat(
                                        J2C_concat(
                                            J2C_concat("   $HDAT_", Str_valueOfI(hdat)),
                                            ":{$info:{$COL: "),
                                        Str_valueOfI(xsize)),
                                    ", $ROW: "),
                                Str_valueOfI(ysize)),
                            ", $SZ: &"),
                        Str_format("%08X", (int64_t)size)),
                    "},\n"),
                formatted),
            "   },\n");
        int8_t *rebuilt = NULL;
        {
            J2CExFrame frame;
            static const int32_t catches[] = { J2C_EX_Exception };
            J2C_ex_push(&frame, catches, 1);
            if (setjmp(frame.jb) == 0) {
                rebuilt = BinBuilder_buildHdatBlock(asBlock, xsize, ysize);
                J2C_ex_pop(&frame);
            } else {
                rebuilt = NULL;
            }
        }
        if (rebuilt != NULL && J2C_ALEN(rebuilt) == J2C_ALEN(data) &&
            memcmp(rebuilt, data, (size_t)J2C_ALEN(data)) == 0) {
            BufferedWriter_write(w, formatted);
            free(formatted);
            return;
        }
        BufferedWriter_write(w, "      // Formato detalhado deste HDAT não reproduz os bytes originais\n");
        BufferedWriter_write(w, "      // (tamanho/colunas diferentes do esperado) — gravado em $RAW para não perder dado.\n");
        free(formatted);
    }
    BinExtractor_writeRaw(w, data, xsize);
}

/* completo: 0 TODO */
bool BinExtractor_writeFormatted(BufferedWriter * w, int8_t * data, int32_t pasta, int32_t hdat, int32_t xsize, int32_t ysize) {
    switch (pasta) {
    case 0:
        switch (hdat) {
        case 7:
        case 44:
        case 137:
        case 138:
        case 154:
        case 271:
        case 272:
        case 273:
        case 274:
        case 275:
        case 276:
        case 277:
        case 278:
        case 279:
            BinExtractor_writeText(w, data, ysize);
            return true;
        }
        return hdatGD_processExtraction(w, data, hdat, xsize, ysize);
    case 3:
    case 5:
        BinExtractor_writeText(w, data, ysize);
        return true;
    case 4:
        return hdatChar_processExtraction(w, data, hdat, xsize, ysize);
    case 6:
        return hdatBack_processExtraction(w, data, hdat, xsize, ysize);
    }
    return false;
}

/* completo: 0 TODO */
void BinExtractor_writeRaw(BufferedWriter * w, int8_t * data, int32_t xsize) {
    int32_t ptr = 0;
    int32_t len = J2C_ALEN(data);
    int32_t perLine = ((xsize > 0) ? xsize : 16);
    BufferedWriter_write(w, "      $RAW:B[\n");
    while ((ptr < len)) {
        {
        BufferedWriter_write(w, "         ");
        for (int32_t c = 0; ((c < perLine) && (ptr < len)); (c++)) {
            {
            BufferedWriter_write(w, J2C_concat(J2C_concat("&", BinExtractor_HEX_TABLE[(data[(ptr++)] & 0xFF)]), ", "));
            }
        }
        BufferedWriter_write(w, "\n");
        }
    }
    BufferedWriter_write(w, "      ],\n");
}

/* completo: 0 TODO */
void BinExtractor_writeText(BufferedWriter * w, int8_t * data, int32_t ysize) {
    BufferedWriter_write(w, "      $TXT:{\n");
    int32_t ptr = 0;
    int32_t len = J2C_ALEN(data);
    for (int32_t i = 0; (i < ysize); (i++)) {
        {
        int8_t * chunk = J2C_NEWARR(int8_t, 0);
        if (((ptr + 2) <= len)) {
            {
            int32_t strLen = (((data[ptr] & 0xFF) << 8) | (data[(ptr + 1)] & 0xFF));
            (ptr += 2);
            if ((strLen > 0)) {
                {
                int32_t available = J2C_minI(strLen, (len - ptr));
                (chunk = J2C_NEWARR(int8_t, available));
                J2C_arraycopy(data, ptr, chunk, 0, available, sizeof(*(chunk)));
                (ptr += available);
                }
            }
            }
        }
        BufferedWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat("         $T_", Str_valueOfI((int32_t)(i))), ":"), BinExtractor_quoteText(chunk)), ",\n"));
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* parcial: 2 TODO */
const char *BinExtractor_quoteText(int8_t *chunk) {
    /* Java: UTF-8 valido -> "texto"; Shift_JIS exato (ida e volta) -> SJIS"texto"; senao \xHH por byte. */
    const uint8_t *p = (const uint8_t *)chunk; int32_t n = (int32_t)J2C_ALEN(chunk), i = 0; bool utf8 = true, hasNul = false;
    const char *prefix = "";
    while (i < n && utf8) {
        uint8_t b = p[i]; int32_t len = b < 0x80 ? 1 : (b >= 0xC2 && b <= 0xDF) ? 2 : (b >= 0xE0 && b <= 0xEF) ? 3 : (b >= 0xF0 && b <= 0xF4) ? 4 : 0;
        if (!len || i + len > n) { utf8 = false; break; }
        for (int32_t k = 1; k < len; k++) if ((p[i + k] & 0xC0) != 0x80) utf8 = false;
        if (utf8 && len == 3 && ((b == 0xE0 && p[i + 1] < 0xA0) || (b == 0xED && p[i + 1] > 0x9F))) utf8 = false;
        if (utf8 && len == 4 && ((b == 0xF0 && p[i + 1] < 0x90) || (b == 0xF4 && p[i + 1] > 0x8F))) utf8 = false;
        i += len;
    }
    for (i = 0; i < n; i++) if (p[i] == 0) hasNul = true;
    const char *dec = NULL;                                   /* texto UTF-8 a escrever (SJIS decodificado), se for o caso */
    if (!utf8 && !hasNul) {
        dec = J2C_sjisDecodeStrict(chunk);
        if (dec) {
            int8_t *back = J2C_sjisFromUtf8(dec);
            if (!back || (int32_t)J2C_ALEN(back) != n || memcmp(back, chunk, (size_t)n) != 0) { free((void *)dec); dec = NULL; }
        }
        if (dec) { prefix = "SJIS"; p = (const uint8_t *)dec; n = (int32_t)strlen(dec); utf8 = true; }
    }
    J2CSB *sb = J2CSB_new();
    J2CSB_append(sb, prefix);
    J2CSB_appendC(sb, '"');
    for (i = 0; i < n; i++) {
        uint8_t b = p[i];
        if (!utf8) { J2CSB_append(sb, "\\x"); J2CSB_append(sb, BinExtractor_HEX_TABLE[b]); }
        else if (b == '\\') J2CSB_append(sb, "\\\\");
        else if (b == '"') J2CSB_append(sb, "\\\"");
        else if (b == '\n') J2CSB_append(sb, "\\n");
        else if (b == '\r') J2CSB_append(sb, "\\r");
        else if (b < 0x20 || b == 0x7F) { J2CSB_append(sb, "\\x"); J2CSB_append(sb, BinExtractor_HEX_TABLE[b]); }
        else { char one[2] = { (char)b, 0 }; J2CSB_append(sb, one); }
    }
    J2CSB_appendC(sb, '"');
    if (dec) free((void *)dec);
    return J2CSB_str(sb);
}

/* parcial: 2 TODO */
Charset * BinExtractor_shiftJis(void) {
    /* O runtime C nao tem java.nio.charset: Shift_JIS (CP932) e feito por J2C_sjisFromUtf8/J2C_sjisDecodeStrict (j2c_sjis.c).
       O ponteiro so serve de marcador "SJIS" para encodeText/decodeExact. */
    static int sjis_tag;
    return (Charset *)&sjis_tag;
}

/* parcial: 10 TODO */
const char * BinExtractor_decodeExact(int8_t * chunk, Charset * cs) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_CharacterCodingException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            CharsetDecoder * dec = J2C_TODO("metodo de objeto sem tipo", "onUnmappableCharacter");
            const char * s = J2C_TODO("metodo de objeto sem tipo", "toString");
            const char * j2c_return_2 = (J2C_arrEquals(Str_getBytes(s), chunk, sizeof(*(Str_getBytes(s)))) ? s : NULL);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_CharacterCodingException)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
const char * BinExtractor_escapeText(const char * s) {
    J2CSB * sb = J2CSB_new();
    for (int32_t i = 0; (i < Str_len(s)); (i++)) {
        {
        uint16_t c = Str_charAt(s, i);
        if ((c == '\\')) {
            J2CSB_append(sb, "\\\\");
        } else if ((c == '"')) {
            J2CSB_append(sb, "\\\"");
        } else if ((c == '\n')) {
            J2CSB_append(sb, "\\n");
        } else if ((c == '\r')) {
            J2CSB_append(sb, "\\r");
        } else if (((c < 0x20) || (c == 0x7F))) {
            J2CSB_append(J2CSB_append(sb, "\\x"), BinExtractor_HEX_TABLE[c]);
        } else {
            J2CSB_appendC(sb, c);
        }
        }
    }
    return J2CSB_str(sb);
}

void BinExtractor__clinit(void) {
    BinExtractor_SKIP_HDATS = J2C_ARRLIT(const char *, 0, 0);
    BinExtractor_HEX_TABLE = J2C_NEWARR(const char *, 256);
    /* static { for (i < 256) HEX_TABLE[i] = String.format("%02X", i); } -- o j2c perdia o laco e o $RAW saia como "&null" */
    for (int32_t i = 0; (i < 256); (i++)) {
        static char hex[256][3];                       /* permanente: Str_format usa o arena do frame, que e liberado */
        hex[i][0] = "0123456789ABCDEF"[(i >> 4) & 15]; hex[i][1] = "0123456789ABCDEF"[i & 15]; hex[i][2] = 0;
        BinExtractor_HEX_TABLE[i] = hex[i];
    }
}

