/* j2c v4: CnvBuilder_2 */
#include "j2c_all.h"

int32_t CnvBuilder_2_IO_BUFFER;
Pattern * CnvBuilder_2_CNV_PATTERN;
void CnvBuilder_2___init(CnvBuilder_2 *self) {
    if (!self) return;
}

CnvBuilder_2 *CnvBuilder_2_new(void) {
    CnvBuilder_2 *self = (CnvBuilder_2 *)J2C_OBJECT_CALLOC(1, sizeof(CnvBuilder_2));
    if (!self) return NULL;
    self->__cls = CnvBuilder_2_CLSID;
    CnvBuilder_2___init(self);
    return self;
}

/* completo: 0 TODO */
int8_t * CnvBuilder_2_build__0(const char * packName, File * cnvFile) {
    const char * content = CnvBuilder_2_readFastText(cnvFile);
    return CnvBuilder_2_build__1(packName, content);
}

/* completo: 0 TODO */
int8_t * CnvBuilder_2_build__1(const char * packName, const char * content) {
    bool isChar = Str_matches(packName, "char\\d{2}");
    Matcher * m = Pattern_matcher(CnvBuilder_2_CNV_PATTERN, content);
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    while (Matcher_find(m)) {
        {
        int32_t src = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        int32_t x = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 2)), (int32_t)(10))));
        int32_t y = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 3)), (int32_t)(10))));
        int32_t w = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 4)), (int32_t)(10))));
        int32_t h = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 5)), (int32_t)(10))));
        if (isChar) {
            {
            (x >>= 1);
            (y >>= 1);
            (w >>= 1);
            (h >>= 1);
            }
        }
        ByteArrayOutputStream_writeArray(out, (src & 0xFF));
        CnvBuilder_2_writeShortBE(out, x);
        CnvBuilder_2_writeShortBE(out, y);
        CnvBuilder_2_writeShortBE(out, w);
        CnvBuilder_2_writeShortBE(out, h);
        }
    }
    return ByteArrayOutputStream_toByteArray(out);
}

/* completo: 0 TODO */
void CnvBuilder_2_writeShortBE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
    OutputStream_writeArray(os, (v & 0xFF));
}

/* parcial: 1 TODO */
const char * CnvBuilder_2_readFastText(File * f) {
    FileInputStream * in = FileInputStream_new(f);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayOutputStream * out = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, CnvBuilder_2_IO_BUFFER);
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

void CnvBuilder_2__clinit(void) {
    CnvBuilder_2_IO_BUFFER = ((2 * 1024) * 1024);
    CnvBuilder_2_CNV_PATTERN = Pattern_compile("\\$src:(-?\\d+),\\s*\\$x:(-?\\d+),\\s*\\$y:(-?\\d+),\\s*\\$w:(-?\\d+),\\s*\\$h:(-?\\d+)");
}

