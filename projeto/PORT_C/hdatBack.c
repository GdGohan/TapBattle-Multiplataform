/* j2c v4: hdatBack */
#include "j2c_all.h"

const char * * hdatBack_HEX_TABLE;
void hdatBack___init(hdatBack *self) {
    if (!self) return;
}

hdatBack *hdatBack_new(void) {
    hdatBack *self = (hdatBack *)J2C_OBJECT_CALLOC(1, sizeof(hdatBack));
    if (!self) return NULL;
    self->__cls = hdatBack_CLSID;
    hdatBack___init(self);
    return self;
}

/* completo: 0 TODO */
bool hdatBack_processExtraction(BufferedWriter * w, int8_t * data, int32_t hdat, int32_t xsize, int32_t ysize) {
    switch (hdat) {
    case 0:
        hdatBack_exHDAT0(w, data, xsize, ysize);
        return true;
    case 2:
        hdatBack_exHDAT2(w, data, xsize, ysize);
        return true;
    default:
        return false;
    }
}

/* completo: 0 TODO */
int8_t * hdatBack_processBuild(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    if (Str_contains(block, "$LOOPS_CENARIO")) {
        return hdatBack_bdHDAT0(block, xsize, ysize, reporter);
    }
    if (Str_contains(block, "$SCROLL_CENARIO_CUTSCENE")) {
        return hdatBack_bdHDAT2(block, xsize, ysize, reporter);
    }
    return NULL;
}

/* completo: 0 TODO */
void hdatBack_exHDAT0(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $LOOPS_CENARIO:{\n");
    BufferedWriter_write(w, "         $PATTERN_POR_COLUNA:[");
    for (int32_t col = 0; ((col < xsize) && (col < J2C_ALEN(data))); (col++)) {
        {
        BufferedWriter_write(w, J2C_concat(Str_valueOfI((int32_t)((data[col] & 0xFF))), ", "));
        }
    }
    BufferedWriter_write(w, "],\n");
    if ((ysize > 1)) {
        {
        BufferedWriter_write(w, "         $LINHAS_EXTRAS_RAW:B[\n");
        for (int32_t row = 1; (row < ysize); (row++)) {
            {
            BufferedWriter_write(w, "            ");
            for (int32_t col = 0; (col < xsize); (col++)) {
                {
                int32_t idx = ((row * xsize) + col);
                if ((idx >= J2C_ALEN(data))) {
                    break;
                }
                BufferedWriter_write(w, J2C_concat(J2C_concat("&", hdatBack_HEX_TABLE[(data[idx] & 0xFF)]), ", "));
                }
            }
            BufferedWriter_write(w, "\n");
            }
        }
        BufferedWriter_write(w, "         ],\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
}

/* parcial: 2 TODO */
int8_t * hdatBack_bdHDAT0(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int32_t w = J2C_maxI(xsize, 0);
    int32_t h = J2C_maxI(ysize, 1);
    int8_t * out = J2C_NEWARR(int8_t, (w * h));
    Matcher * mBase = Pattern_matcher(Pattern_compile("\\$PATTERN_POR_COLUNA:\\[([^\\]]*)\\]"), block);
    if (Matcher_find(mBase)) {
        {
        const char * * vals = Str_split(Str_trim(Matcher_group(mBase, 1)), ",");
        if ((J2C_ALEN(vals) > w)) {
            {
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), "$PATTERN_POR_COLUNA"), 0), Matcher_group(mBase, NULL)), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$PATTERN_POR_COLUNA tem ", Str_valueOfI((int32_t)(J2C_ALEN(vals)))), " valores, mas XSIZE é "), Str_valueOfI((int32_t)(w))), " — valores excedentes serão descartados")));
            }
        }
        for (int32_t col = 0; ((col < J2C_ALEN(vals)) && (col < w)); (col++)) {
            {
            const char * v = Str_trim(vals[col]);
            if (Str_isEmpty(v)) {
                continue;
            }
            void * parsed = hdatBack_parseByteValue(v, "$PATTERN_POR_COLUNA", 0, reporter, Matcher_group(mBase, NULL));
            if ((parsed != NULL)) {
                (out[col] = ((int8_t)(((intptr_t)(parsed) & (intptr_t)(0xFF)))));
            }
            }
        }
        }
    }
    Matcher * mExtra = Pattern_matcher(Pattern_compileFlags("\\$LINHAS_EXTRAS_RAW:B\\[(.*?)\\]", Pattern_DOTALL), block);
    if (Matcher_find(mExtra)) {
        {
        Matcher * hex = Pattern_matcher(Pattern_compile("&([0-9A-Fa-f]{2})"), Matcher_group(mExtra, 1));
        int32_t idx = w;
        while ((Matcher_find(hex) && (idx < J2C_ALEN(out)))) {
            {
            (out[(idx++)] = ((int8_t)(((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(hex, 1)), (int32_t)(16)))))));
            }
        }
        }
    }
    return out;
}

/* completo: 0 TODO */
void hdatBack_exHDAT2(BufferedWriter * w, int8_t * data, int32_t xsize, int32_t ysize) {
    BufferedWriter_write(w, "      $SCROLL_CENARIO_CUTSCENE:{\n");
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $SCROLL_RAPIDO: ", Str_valueOfI((int32_t)(((J2C_ALEN(data) > 0) ? (data[0] & 0xFF) : 0)))), ",  // prio 201, 24/tick\n"));
    BufferedWriter_write(w, J2C_concat(J2C_concat("         $SCROLL_LENTO: ", Str_valueOfI((int32_t)(((J2C_ALEN(data) > 1) ? (data[1] & 0xFF) : 0)))), ",  // prio 200, 12/tick\n"));
    BufferedWriter_write(w, "      },\n");
    int32_t used = 2;
    int32_t total = (J2C_maxI(xsize, 0) * J2C_maxI(ysize, 1));
    if (((total > used) && (J2C_ALEN(data) > used))) {
        {
        BufferedWriter_write(w, "      $EXTRA_RAW:B[\n");
        int32_t ptr = used;
        while ((ptr < J2C_ALEN(data))) {
            {
            BufferedWriter_write(w, "         ");
            for (int32_t c = 0; ((c < xsize) && (ptr < J2C_ALEN(data))); (c++)) {
                {
                BufferedWriter_write(w, J2C_concat(J2C_concat("&", hdatBack_HEX_TABLE[(data[(ptr++)] & 0xFF)]), ", "));
                }
            }
            BufferedWriter_write(w, "\n");
            }
        }
        BufferedWriter_write(w, "      ],\n");
        }
    }
}

/* completo: 0 TODO */
int8_t * hdatBack_bdHDAT2(const char * block, int32_t xsize, int32_t ysize, ErrorReporter * reporter) {
    int32_t w = J2C_maxI(xsize, 2);
    int32_t h = J2C_maxI(ysize, 1);
    int8_t * out = J2C_NEWARR(int8_t, (w * h));
    Matcher * mA = Pattern_matcher(Pattern_compile("\\$SCROLL_RAPIDO:\\s*(-?[\\d.]+)"), block);
    if (Matcher_find(mA)) {
        {
        void * v = hdatBack_parseByteValue(Matcher_group(mA, 1), "$SCROLL_RAPIDO", 2, reporter, Matcher_group(mA, NULL));
        if ((v != NULL)) {
            (out[0] = ((int8_t)(((intptr_t)(v) & (intptr_t)(0xFF)))));
        }
        }
    } else {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$SCROLL_RAPIDO"), 2), "$SCROLL_CENARIO_CUTSCENE presente, mas $SCROLL_RAPIDO não foi encontrado"));
        }
    }
    Matcher * mB = Pattern_matcher(Pattern_compile("\\$SCROLL_LENTO:\\s*(-?[\\d.]+)"), block);
    if ((Matcher_find(mB) && (J2C_ALEN(out) > 1))) {
        {
        void * v = hdatBack_parseByteValue(Matcher_group(mB, 1), "$SCROLL_LENTO", 2, reporter, Matcher_group(mB, NULL));
        if ((v != NULL)) {
            (out[1] = ((int8_t)(((intptr_t)(v) & (intptr_t)(0xFF)))));
        }
        }
    } else if ((!Matcher_find(mB))) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), "$SCROLL_LENTO"), 2), "$SCROLL_CENARIO_CUTSCENE presente, mas $SCROLL_LENTO não foi encontrado"));
        }
    }
    Matcher * mExtra = Pattern_matcher(Pattern_compileFlags("\\$EXTRA_RAW:B\\[(.*?)\\]", Pattern_DOTALL), block);
    if (Matcher_find(mExtra)) {
        {
        Matcher * hex = Pattern_matcher(Pattern_compile("&([0-9A-Fa-f]{2})"), Matcher_group(mExtra, 1));
        int32_t idx = 2;
        while ((Matcher_find(hex) && (idx < J2C_ALEN(out)))) {
            {
            (out[(idx++)] = ((int8_t)(((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(hex, 1)), (int32_t)(16)))))));
            }
        }
        }
    }
    return out;
}

/* completo: 0 TODO */
void * hdatBack_parseByteValue(const char * raw, const char * fieldTag, int32_t hdatIndex, ErrorReporter * reporter, const char * rawLine) {
    const char * trimmed = Str_trim(raw);
    if (Str_contains(trimmed, ".")) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), hdatIndex), rawLine), J2C_concat(J2C_concat(J2C_concat(fieldTag, " espera um inteiro, mas recebeu \""), trimmed), "\" (valor decimal)")));
        }
    }
    int32_t volatile value;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (value = ((int32_t)(((double)(J2C_parseDouble((const char *)(trimmed)))))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                void * e = j2c_te1;
                (void)e;
                ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), hdatIndex), rawLine), J2C_concat(J2C_concat(J2C_concat(fieldTag, " espera um valor numérico, mas recebeu \""), trimmed), "\"")));
                return NULL;
            }
        }
    }
    if (((value < 0) || (value > 255))) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), fieldTag), hdatIndex), rawLine), J2C_concat(J2C_concat(J2C_concat(J2C_concat(fieldTag, " = "), Str_valueOfI((int32_t)(value))), " está fora do range de byte (0-255) — será truncado para "), Str_valueOfI((int32_t)((value & 0xFF))))));
        }
    }
    return value;
}

void hdatBack__clinit(void) {
    hdatBack_HEX_TABLE = J2C_NEWARR(const char *, 256);
    /* static { for (i < 256) HEX_TABLE[i] = String.format("%02X", i); } -- o j2c perdia o laco */
    for (int32_t i = 0; (i < 256); (i++)) {
        static char hex[256][3];                       /* permanente: Str_format usa o arena do frame, que e liberado */
        hex[i][0] = "0123456789ABCDEF"[(i >> 4) & 15]; hex[i][1] = "0123456789ABCDEF"[i & 15]; hex[i][2] = 0;
        hdatBack_HEX_TABLE[i] = hex[i];
    }
}

