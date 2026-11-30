/* j2c v4: Text00Builder_2 */
#include "j2c_all.h"

int32_t Text00Builder_2_IO_BUFFER;
Pattern * Text00Builder_2_COL_PATTERN;
Pattern * Text00Builder_2_ROW_PATTERN;
Pattern * Text00Builder_2_TEXT_PATTERN;
void Text00Builder_2___init(Text00Builder_2 *self) {
    if (!self) return;
}

Text00Builder_2 *Text00Builder_2_new(void) {
    Text00Builder_2 *self = (Text00Builder_2 *)J2C_OBJECT_CALLOC(1, sizeof(Text00Builder_2));
    if (!self) return NULL;
    self->__cls = Text00Builder_2_CLSID;
    Text00Builder_2___init(self);
    return self;
}

/* completo: 0 TODO */
int8_t * Text00Builder_2_build__0(File * txtFile) {
    const char * content = Text00Builder_2_readFastText(txtFile);
    return Text00Builder_2_build__1(content);
}

/* completo: 0 TODO */
int8_t * Text00Builder_2_build__1(const char * content) {
    int32_t col = Text00Builder_2_extractInt(content, Text00Builder_2_COL_PATTERN);
    int32_t row = Text00Builder_2_extractInt(content, Text00Builder_2_ROW_PATTERN);
    ByteArrayOutputStream * textData = ByteArrayOutputStream_new();
    Matcher * m = Pattern_matcher(Text00Builder_2_TEXT_PATTERN, content);
    int32_t count = 0;
    while ((Matcher_find(m) && (count < row))) {
        {
        const char * raw = Matcher_group(m, 1);
        const char * str = Text00Builder_2_unescapeQuotes(raw);
        int8_t * bytes = Str_getBytes(str);
        ByteArrayOutputStream_writeArray(textData, (((uint32_t)(intptr_t)(J2C_ALEN(bytes)) >> (8)) & 0xFF));
        ByteArrayOutputStream_writeArray(textData, (J2C_ALEN(bytes) & 0xFF));
        ByteArrayOutputStream_writeArray(textData, bytes);
        (count++);
        }
    }
    while ((count < row)) {
        {
        ByteArrayOutputStream_writeArray(textData, 0);
        ByteArrayOutputStream_writeArray(textData, 0);
        (count++);
        }
    }
    int8_t * payload = ByteArrayOutputStream_toByteArray(textData);
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    Text00Builder_2_writeShortLE(out, 1);
    Text00Builder_2_writeIntLE(out, 10);
    Text00Builder_2_writeShortLE(out, col);
    Text00Builder_2_writeShortLE(out, row);
    ByteArrayOutputStream_writeArray(out, payload);
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
int32_t Text00Builder_2_extractInt(const char * src, Pattern * p) {
    Matcher * m = Pattern_matcher(p, src);
    return (Matcher_find(m) ? ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))) : 0);
}

/* completo: 0 TODO */
const char * Text00Builder_2_unescapeQuotes(const char * s) {
    if ((Str_indexOf(s, "\\\"") < 0)) {
        return s;
    }
    J2CSB * sb = J2CSB_new();
    for (int32_t i = 0; (i < Str_len(s)); (i++)) {
        {
        uint16_t c = Str_charAt(s, i);
        if ((((c == '\\') && ((i + 1) < Str_len(s))) && (Str_charAt(s, (i + 1)) == '"'))) {
            {
            J2CSB_append(sb, '"');
            (i++);
            }
        } else {
            {
            J2CSB_append(sb, c);
            }
        }
        }
    }
    return J2CSB_str(sb);
}

/* parcial: 1 TODO */
const char * Text00Builder_2_readFastText(File * f) {
    FileInputStream * in = FileInputStream_new(f);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayOutputStream * out = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, Text00Builder_2_IO_BUFFER);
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
void Text00Builder_2_writeShortLE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (v & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
}

/* completo: 0 TODO */
void Text00Builder_2_writeIntLE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (v & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (16)) & 0xFF));
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (24)) & 0xFF));
}

void Text00Builder_2__clinit(void) {
    Text00Builder_2_IO_BUFFER = ((2 * 1024) * 1024);
    Text00Builder_2_COL_PATTERN = Pattern_compile("\\$COL:\\s*(\\d+)");
    Text00Builder_2_ROW_PATTERN = Pattern_compile("\\$ROW:\\s*(\\d+)");
    Text00Builder_2_TEXT_PATTERN = Pattern_compileFlags("\\$T_\\d+:\\\"(.*?)\\\",", J2C_TODO("campo externo estatico", "Pattern.DOTALL"));
}

