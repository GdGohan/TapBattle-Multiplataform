/* Runtime de excecoes (Tools/templates/j2c_except.c) com o mesmo formato que o j2c.py gera. */
#include "j2c_all.h"
#include <stdio.h>

static int bad;
#define CHECK(c, m) do { if (c) printf("ok: %s\n", m); else { printf("FALHOU: %s\n", m); bad++; } } while (0)

static int inner_calls;
static int32_t parse_or(const char *s, int32_t def) {          /* try { return parseInt(s); } catch (NFE) { return def; } */
    J2CExFrame f; static const int32_t c[] = { J2C_EX_NumberFormatException };
    J2C_ex_push(&f, c, 1);
    if (setjmp(f.jb) == 0) { int32_t r = J2C_parseInt(s); J2C_ex_pop(&f); return r; }
    else { (void)f.exc; return def; }
}
static void thrower(void) { inner_calls++; J2C_throw(J2C_ex_new(J2C_EX_FileNotFoundException, "x.txt")); inner_calls += 100; }

int main(void) {
    j2c_clinit_all();
    CHECK(parse_or("123", -1) == 123, "parseInt valido");
    CHECK(parse_or("12a", -1) == -1, "parseInt invalido -> NumberFormatException capturada");
    CHECK(parse_or(" 5", -1) == -1, "parseInt com espaco lanca (como no Java)");
    CHECK(parse_or("-2147483648", 0) == INT32_MIN, "limite inferior");
    CHECK(parse_or("2147483648", -7) == -7, "estouro lanca");
    CHECK(J2C_parseInt("42x") == 42, "sem try ativo: segue o caminho antigo (strtol)");

    /* aninhado: o interno so pega IOException; FileNotFound chega a ele */
    volatile int path = 0; volatile int fin = 0;
    J2CExFrame outer; static const int32_t oc[] = { J2C_EX_Exception };
    J2C_ex_push(&outer, oc, 1);
    if (setjmp(outer.jb) == 0) {
        J2CExFrame in; static const int32_t ic[] = { J2C_EX_NumberFormatException, J2C_EX_Throwable };   /* + finally */
        J2C_ex_push(&in, ic, 2);
        if (setjmp(in.jb) == 0) { thrower(); J2C_ex_pop(&in); }
        else {
            void *e = in.exc;
            if (J2C_ex_is(e, J2C_EX_NumberFormatException)) path = 1;
            else { fin++; J2C_throw(e); }                     /* finally + relanca */
        }
        path = 2;                                               /* nao deve chegar */
        J2C_ex_pop(&outer);
    } else {
        void *e = outer.exc;
        path = J2C_ex_is(e, J2C_EX_IOException) ? 3 : 4;
        CHECK(!strcmp(J2C_ex_getMessage(e), "x.txt"), "getMessage");
        printf("toString: %s\n", J2C_ex_toString(e));
    }
    CHECK(path == 3, "FileNotFound passou pelo finally interno e foi pego como IOException no externo");
    CHECK(fin == 1, "finally interno rodou uma vez");
    CHECK(inner_calls == 1, "nada depois do throw rodou");
    CHECK(!J2C_throw(J2C_ex_new(J2C_EX_IllegalStateException, "solto")), "sem quadro que capture: J2C_throw devolve false");
    CHECK(J2C_ex_is(J2C_ex_new(J2C_EX_NumberFormatException, NULL), J2C_EX_RuntimeException), "NFE e RuntimeException");
    CHECK(!J2C_ex_is(J2C_ex_new(J2C_EX_OutOfMemoryError, NULL), J2C_EX_Exception), "Error nao e Exception");
    printf("%s\n", bad ? "RESULTADO: FALHAS" : "RESULTADO: OK");
    return bad;
}
