/* j2c v4: BinBuilder_2 */
#include "j2c_all.h"

int32_t BinBuilder_2_IO_BUFFER;
Charset * BinBuilder_2_UTF8;
Pattern * BinBuilder_2_COUNT_PATTERN;
Pattern * BinBuilder_2_COL_PATTERN;
Pattern * BinBuilder_2_ROW_PATTERN;
Pattern * BinBuilder_2_TXT_PATTERN;
Pattern * BinBuilder_2_RAW_PATTERN;
Pattern * BinBuilder_2_SOUND_PATTERN;
Pattern * BinBuilder_2_INIT_CHAR_PATTERN;
Pattern * BinBuilder_2_SIMPLE_BYTE_PATTERN;
Pattern * BinBuilder_2_BACKGROUND_PATTERN;
void BinBuilder_2___init(BinBuilder_2 *self) {
    if (!self) return;
}

BinBuilder_2 *BinBuilder_2_new(void) {
    BinBuilder_2 *self = (BinBuilder_2 *)J2C_OBJECT_CALLOC(1, sizeof(BinBuilder_2));
    if (!self) return NULL;
    self->__cls = BinBuilder_2_CLSID;
    BinBuilder_2___init(self);
    return self;
}

/* completo: 0 TODO */
int8_t * BinBuilder_2_build__0(File * txtFile) {
    const char * content = BinBuilder_2_readFastText(txtFile);
    return BinBuilder_2_build__1(content);
}

/* completo: 0 TODO */
int8_t * BinBuilder_2_build__1(const char * content) {
    Matcher * mCount = Pattern_matcher(BinBuilder_2_COUNT_PATTERN, content);
    if ((!Matcher_find(mCount))) {
        {
        if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_Exception, (const char *)("Tag $COUNT não encontrada."))))) return (int8_t *)0;   /* ninguem captura: sai como o Java (sem o crash) */
        }
    }
    int32_t count = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(mCount, 1)), (int32_t)(10))));
    ByteArrayOutputStream * header = ByteArrayOutputStream_new();
    ByteArrayOutputStream * body = ByteArrayOutputStream_new();
    int32_t dataOffset = (2 + (count * 8));
    for (int32_t i = 0; (i < count); (i++)) {
        {
        const char * block = BinBuilder_2_getBalancedBlock(content, J2C_concat(J2C_concat("$HDAT_", Str_valueOfI((int32_t)(i))), ":"));
        int32_t col = 0;
        int32_t row = 0;
        int8_t * data = J2C_NEWARR(int8_t, 0);
        if ((block != NULL)) {
            {
            (col = BinBuilder_2_extractInt(block, BinBuilder_2_COL_PATTERN));
            (row = BinBuilder_2_extractInt(block, BinBuilder_2_ROW_PATTERN));
            (data = BinBuilder_2_buildInnerBlock(block));
            }
        }
        BinBuilder_2_writeIntLE(header, dataOffset);
        BinBuilder_2_writeShortLE(header, col);
        BinBuilder_2_writeShortLE(header, row);
        ByteArrayOutputStream_writeArray(body, data);
        (dataOffset += J2C_ALEN(data));
        }
    }
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    BinBuilder_2_writeShortLE(out, count);
    ByteArrayOutputStream_writeArray(out, ByteArrayOutputStream_toByteArray(header));
    ByteArrayOutputStream_writeArray(out, ByteArrayOutputStream_toByteArray(body));
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
int8_t * BinBuilder_2_buildInnerBlock(const char * block) {
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    if (Str_contains(block, "$TXT:")) {
        {
        Matcher * m = Pattern_matcher(BinBuilder_2_TXT_PATTERN, block);
        while (Matcher_find(m)) {
            {
            int8_t * b = Str_getBytes(BinBuilder_2_unescape(Matcher_group(m, 1)));
            BinBuilder_2_writeShortBE(out, J2C_ALEN(b));
            ByteArrayOutputStream_writeArray(out, b);
            }
        }
        }
    } else if (Str_contains(block, "$RAW:B[")) {
        {
        int32_t s = Str_indexOfC(block, '[');
        int32_t e = Str_lastIndexOfCharFrom(block, ']', Str_len(block) - 1);
        if (((s != (-1)) && (e > s))) {
            {
            Matcher * m = Pattern_matcher(BinBuilder_2_RAW_PATTERN, Str_sub2(block, s, e));
            while (Matcher_find(m)) {
                {
                ByteArrayOutputStream_writeArray(out, ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(16)))));
                }
            }
            }
        }
        }
    } else if (Str_contains(block, "$SOUND")) {
        {
        Matcher * m = Pattern_matcher(BinBuilder_2_SOUND_PATTERN, block);
        while (Matcher_find(m)) {
            {
            ByteArrayOutputStream_writeArray(out, ((((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))) + 1) & 0xFF));
            ByteArrayOutputStream_writeArray(out, ((((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 2)), (int32_t)(10)))) != 0) ? 1 : 0));
            }
        }
        }
    } else if (Str_contains(block, "$INIT_CHAR_VALUES")) {
        {
        Matcher * m = Pattern_matcher(BinBuilder_2_INIT_CHAR_PATTERN, block);
        while (Matcher_find(m)) {
            {
            for (int32_t i = 1; (i <= 10); (i++)) {
                {
                ByteArrayOutputStream_writeArray(out, (((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, i)), (int32_t)(10)))) & 0xFF));
                }
            }
            }
        }
        }
    } else if ((Str_contains(block, "$EXP_NEXT_LEVEL") || Str_contains(block, "$DEF_CHARS"))) {
        {
        Matcher * m = Pattern_matcher(BinBuilder_2_SIMPLE_BYTE_PATTERN, block);
        while (Matcher_find(m)) {
            {
            ByteArrayOutputStream_writeArray(out, (((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))) & 0xFF));
            }
        }
        }
    } else if (Str_contains(block, "$DEF_BACKGROUND")) {
        {
        Matcher * m = Pattern_matcher(BinBuilder_2_BACKGROUND_PATTERN, block);
        if (Matcher_find(m)) {
            {
            ByteArrayOutputStream_writeArray(out, (((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))) & 0xFF));
            }
        }
        }
    }
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
int32_t BinBuilder_2_extractInt(const char * src, Pattern * p) {
    Matcher * m = Pattern_matcher(p, src);
    return (Matcher_find(m) ? ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))) : 0);
}

/* completo: 0 TODO */
const char * BinBuilder_2_unescape(const char * s) {
    J2CSB * sb = J2CSB_new();
    for (int32_t i = 0; (i < Str_len(s)); (i++)) {
        {
        uint16_t c = Str_charAt(s, i);
        if (((c == '\\') && ((i + 1) < Str_len(s)))) {
            {
            uint16_t n = Str_charAt(s, (i + 1));
            if ((n == 'n')) {
                {
                J2CSB_append(sb, '\n');
                (i++);
                continue;
                }
            }
            if ((n == 'r')) {
                {
                J2CSB_append(sb, '\r');
                (i++);
                continue;
                }
            }
            if ((n == '"')) {
                {
                J2CSB_append(sb, '"');
                (i++);
                continue;
                }
            }
            if ((n == '\\')) {
                {
                J2CSB_append(sb, '\\');
                (i++);
                continue;
                }
            }
            }
        }
        J2CSB_append(sb, c);
        }
    }
    return J2CSB_str(sb);
}

/* completo: 0 TODO */
const char * BinBuilder_2_getBalancedBlock(const char * text, const char * key) {
    int32_t start = Str_indexOf(text, key);
    if ((start < 0)) {
        return NULL;
    }
    int32_t brace = Str_indexOfCharFrom(text, '{', start);
    if ((brace < 0)) {
        return NULL;
    }
    int32_t depth = 0;
    for (int32_t i = brace; (i < Str_len(text)); (i++)) {
        {
        uint16_t c = Str_charAt(text, i);
        if ((c == '{')) {
            (depth++);
        } else if (((c == '}') && ((--depth) == 0))) {
            {
            return Str_sub2(text, start, (i + 1));
            }
        }
        }
    }
    return NULL;
}

/* parcial: 1 TODO */
const char * BinBuilder_2_readFastText(File * f) {
    FileInputStream * in = FileInputStream_new(f);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayOutputStream * out = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, BinBuilder_2_IO_BUFFER);
            int32_t volatile r;
            while (((r = InputStream_readArray(((InputStream *)(in)), buf)) != (-1))) {
                {
                ByteArrayOutputStream_write(out, buf, 0, r);
                }
            }
            const char * j2c_return_2 = J2C_TODO("new de classe externa", "String");
            J2C_ex_pop(&j2c_tf1);
            FileInputStream_close(in);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                FileInputStream_close(in);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            FileInputStream_close(in);
        }
    }
}

/* completo: 0 TODO */
void BinBuilder_2_writeShortLE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (v & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
}

/* completo: 0 TODO */
void BinBuilder_2_writeShortBE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
    OutputStream_writeArray(os, (v & 0xFF));
}

/* completo: 0 TODO */
void BinBuilder_2_writeIntLE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (v & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (16)) & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (24)) & 0xFF));
}

void BinBuilder_2__clinit(void) {
    BinBuilder_2_IO_BUFFER = ((2 * 1024) * 1024);
    BinBuilder_2_UTF8 = J2C_TODO("metodo de objeto sem tipo", "forName");
    BinBuilder_2_COUNT_PATTERN = Pattern_compile("\\$COUNT:\\s*(\\d+)");
    BinBuilder_2_COL_PATTERN = Pattern_compile("\\$COL:\\s*(\\d+)");
    BinBuilder_2_ROW_PATTERN = Pattern_compile("\\$ROW:\\s*(\\d+)");
    BinBuilder_2_TXT_PATTERN = Pattern_compileFlags("\\$T_\\d+:\\s*\"(.*?)\",", J2C_TODO("campo externo estatico", "Pattern.DOTALL"));
    BinBuilder_2_RAW_PATTERN = Pattern_compile("&([0-9A-Fa-f]{2})");
    BinBuilder_2_SOUND_PATTERN = Pattern_compile("\\$id:\\s*(-?\\d+),\\s*\\$loop:\\s*(\\d+)");
    BinBuilder_2_INIT_CHAR_PATTERN = Pattern_compile(J2C_concat(J2C_concat(J2C_concat(J2C_concat("\\$level:(\\d+),\\s*\\$exp:(\\d+),\\s*", "\\$card1:(\\d+),\\s*\\$card2:(\\d+),\\s*"), "\\$card3:(\\d+),\\s*\\$card4:(\\d+),\\s*"), "\\$card5:(\\d+),\\s*\\$card6:(\\d+),\\s*"), "\\$card7:(\\d+),\\s*\\$card8:(\\d+)"));
    BinBuilder_2_SIMPLE_BYTE_PATTERN = Pattern_compile("(?:\\$LVL_\\d+|\\$index|\\$isDef):\\s*(\\d+)");
    BinBuilder_2_BACKGROUND_PATTERN = Pattern_compile("\\$DEF_BACKGROUND:(\\d+)");
}

