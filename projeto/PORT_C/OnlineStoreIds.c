/* j2c v4: OnlineStoreIds */
#include "j2c_all.h"

Pattern * OnlineStoreIds_CHARDEMO;
Pattern * OnlineStoreIds_HEADER;
void OnlineStoreIds___init(OnlineStoreIds *self) {
    if (!self) return;
}

OnlineStoreIds *OnlineStoreIds_new(void) {
    OnlineStoreIds *self = (OnlineStoreIds *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreIds));
    if (!self) return NULL;
    self->__cls = OnlineStoreIds_CLSID;
    OnlineStoreIds___init(self);
    return self;
}

/* completo: 0 TODO */
Header * OnlineStoreIds_parseHeader(const char * inner) {
    if ((inner == NULL)) {
        return NULL;
    }
    Matcher * m = Pattern_matcher(OnlineStoreIds_HEADER, inner);
    if ((!Matcher_matches(m))) {
        return NULL;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Header * j2c_return_2 = Header_new(((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10)))), (Matcher_group(m, 2) != NULL));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t OnlineStoreIds_proximoId(Iterable * nomesDeArquivo) {
    int32_t volatile max = (-1);
    if ((nomesDeArquivo != NULL)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(nomesDeArquivo); j2c_iNone++) {
            const char * n = (const char *)J2CList_get(nomesDeArquivo, j2c_iNone);
            {
            if ((n == NULL)) {
                continue;
            }
            Matcher * m = Pattern_matcher(OnlineStoreIds_CHARDEMO, Str_trim(n));
            if ((!Matcher_matches(m))) {
                continue;
            }
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    (max = fmax(max, ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))))));
                    J2C_ex_pop(&j2c_tf1);
                } else {
                    void *j2c_te1 = j2c_tf1.exc;
                    if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                        void * ignored = j2c_te1;
                        (void)ignored;
                    }
                }
            }
            }
        }
        }
    }
    return (max + 1);
}

/* completo: 0 TODO */
const char * OnlineStoreIds_ultimoSegmento(const char * url) {
    if ((url == NULL)) {
        return "";
    }
    int32_t q = Str_indexOfC(url, '?');
    if ((q >= 0)) {
        (url = Str_sub2(url, 0, q));
    }
    int32_t s = Str_lastIndexOfCharFrom(url, '/', Str_len(url) - 1);
    return ((s >= 0) ? Str_sub(url, (s + 1)) : url);
}

/* parcial: 2 TODO */
const char * OnlineStoreIds_nomeLocal(const char * url, int32_t posicao, int32_t id) {
    const char * n = Str_toLower(OnlineStoreIds_ultimoSegmento(url));
    const char * nn = J2C_TODO("metodo de objeto sem tipo", "format");
    const char * prefixo = NULL;
    if (Str_startsWith(n, "chardemo")) {
        (prefixo = "chardemo");
    } else if (Str_startsWith(n, "charf")) {
        (prefixo = "charf00");
    } else if (Str_startsWith(n, "char")) {
        (prefixo = "char");
    } else {
        (prefixo = ((posicao == 2) ? "chardemo" : ((posicao == 3) ? "charf00" : "char")));
    }
    return J2C_concat(J2C_concat(prefixo, nn), ".pac");
}

void OnlineStoreIds__clinit(void) {
    OnlineStoreIds_CHARDEMO = Pattern_compileFlags("^chardemo(\\d+)\\.pac$", J2C_TODO("campo externo estatico", "Pattern.CASE_INSENSITIVE"));
    OnlineStoreIds_HEADER = Pattern_compile("^\\s*(\\d+)\\s*(-\\s*[rR])?\\s*$");
}

