/* j2c v4: HdatTabela */
#include "j2c_all.h"

void HdatTabela___init(HdatTabela *self) {
    if (!self) return;
}

HdatTabela *HdatTabela_new(void) {
    HdatTabela *self = (HdatTabela *)J2C_OBJECT_CALLOC(1, sizeof(HdatTabela));
    if (!self) return NULL;
    self->__cls = HdatTabela_CLSID;
    HdatTabela___init(self);
    return self;
}

/* completo: 0 TODO */
const char * HdatTabela_rotulo(const char * * nomes, int32_t linha) {
    return ((((nomes != NULL) && (linha < J2C_ALEN(nomes))) && (nomes[linha] != NULL)) ? nomes[linha] : J2C_concat("LINHA_", Str_valueOfI((int32_t)(linha))));
}

/* parcial: 2 TODO */
bool HdatTabela_escrever(BufferedWriter * w, const char * tag, const char * * doc, int8_t * data, int32_t xsize, int32_t ysize, bool shorts, const char * * nomes) {
    int32_t cel = (shorts ? 2 : 1);
    if (((((xsize <= 0) || (ysize <= 0)) || (data == NULL)) || (J2C_ALEN(data) != ((xsize * ysize) * cel)))) {
        return false;
    }
    BufferedWriter_write(w, J2C_concat(J2C_concat("      ", tag), ":{\n"));
    if ((doc != NULL)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(doc); j2c_iNone++) {
            const char * d = doc[j2c_iNone];
            BufferedWriter_write(w, J2C_concat(J2C_concat("         // ", d), "\n"));
        }
        BufferedWriter_write(w, "\n");
        }
    }
    for (int32_t l = 0; (l < ysize); (l++)) {
        {
        BufferedWriter_write(w, J2C_concat(J2C_concat("         $", HdatTabela_rotulo(nomes, l)), ": ["));
        for (int32_t c = 0; (c < xsize); (c++)) {
            {
            int32_t p = (((l * xsize) + c) * cel);
            int32_t v = (shorts ? ((int16_t)(((data[p] & 0xFF) | ((data[(p + 1)] & 0xFF) << 8)))) : (data[p] & 0xFF));
            BufferedWriter_write(w, J2C_TODO("metodo de objeto sem tipo", "valueOf"));
            if ((c < (xsize - 1))) {
                BufferedWriter_write(w, ", ");
            }
            }
        }
        BufferedWriter_write(w, "],\n");
        }
    }
    BufferedWriter_write(w, "      },\n");
    return true;
}

/* parcial: 5 TODO */
int8_t * HdatTabela_compilar(const char * block, int32_t xsize, int32_t ysize, bool shorts, const char * * nomes, int32_t hdatIndex, ErrorReporter * reporter) {
    int32_t cel = (shorts ? 2 : 1);
    if (((xsize <= 0) || (ysize <= 0))) {
        return J2C_NEWARR(int8_t, 0);
    }
    int8_t * data = J2C_NEWARR(int8_t, ((xsize * ysize) * cel));
    int32_t min = (shorts ? (-32768) : 0);
    int32_t max = (shorts ? 65535 : 255);
    for (int32_t l = 0; (l < ysize); (l++)) {
        {
        const char * nome = HdatTabela_rotulo(nomes, l);
        Matcher * m = Pattern_matcher(Pattern_compile(J2C_concat(J2C_concat("\\$", Str_valueOfI((int32_t)(J2C_TODO("API externa sem stub", "Pattern.quote")))), ":\\s*\\[([^\\]]*)\\]")), block);
        if ((!Matcher_find(m))) {
            {
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), J2C_concat("$", nome)), hdatIndex), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", nome), " não encontrado — linha "), Str_valueOfI((int32_t)(l))), " fica zerada")));
            continue;
            }
        }
        const char * * partes = Str_split(Matcher_group(m, 1), ",");
        for (int32_t c = 0; ((c < xsize) && (c < J2C_ALEN(partes))); (c++)) {
            {
            const char * raw = Str_trim(partes[c]);
            if ((Str_len(raw) == 0)) {
                continue;
            }
            int32_t volatile v;
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    (v = ((int32_t)(((double)(J2C_parseDouble((const char *)(raw)))))));
                    J2C_ex_pop(&j2c_tf1);
                } else {
                    void *j2c_te1 = j2c_tf1.exc;
                    if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                        void * e = j2c_te1;
                        (void)e;
                        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", nome), "["), Str_valueOfI((int32_t)(c))), "]")), hdatIndex), Matcher_group(m, NULL)), J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", nome), "["), Str_valueOfI((int32_t)(c))), "] espera um número, mas recebeu \""), raw), "\"")));
                        continue;
                    }
                }
            }
            if (((v < min) || (v > max))) {
                {
                ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(CompileError_builder(), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", nome), "["), Str_valueOfI((int32_t)(c))), "]")), hdatIndex), Matcher_group(m, NULL)), J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", nome), "["), Str_valueOfI((int32_t)(c))), "] = "), Str_valueOfI((int32_t)(v))), " está fora do range ["), Str_valueOfI((int32_t)(min))), ".."), Str_valueOfI((int32_t)(max))), "]")));
                }
            }
            int32_t p = (((l * xsize) + c) * cel);
            (data[p] = ((int8_t)((v & 0xFF))));
            if (shorts) {
                (data[(p + 1)] = ((int8_t)(((v >> 8) & 0xFF))));
            }
            }
        }
        if ((J2C_ALEN(partes) < xsize)) {
            {
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_rawLine(Builder_hdatIndex(Builder_fieldTag(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), J2C_concat("$", nome)), hdatIndex), Matcher_group(m, NULL)), J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("$", nome), " tem "), Str_valueOfI((int32_t)(J2C_ALEN(partes)))), " valor(es), $COL pede "), Str_valueOfI((int32_t)(xsize))), " — o resto fica 0")));
            }
        }
        }
    }
    return data;
}

