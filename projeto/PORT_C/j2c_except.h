/* j2c_except.h - excecoes Java (try/catch/finally/throw) para o codigo gerado pelo j2c.py.
 *
 * Modelo: cada `try` cujo corpo PODE lancar (analise do j2c.py) vira um quadro J2CExFrame com setjmp,
 * empilhado por thread. `throw` (J2C_throw) procura o quadro mais interno que captura o tipo e faz
 * longjmp ate ele, desempilhando os intermediarios.
 *
 * Compatibilidade: se NENHUM quadro ativo captura a excecao, J2C_throw devolve false e o chamador segue
 * pelo caminho antigo (NULL/0). No Java a thread morreria; no port isso mantem o comportamento das rodadas
 * anteriores para excecoes nao tratadas.
 *
 * Quem lanca no runtime C: throw explicito do Java; Integer/Long/Float/Double.parseX e valueOf(String)
 * (NumberFormatException); abrir arquivo/asset inexistente (FileNotFoundException).
 * NAO emulado: NullPointerException e ArrayIndexOutOfBoundsException implicitas (seriam um teste em cada
 * acesso; no C o acesso invalido continua sendo um erro de memoria).
 */
#ifndef J2C_EXCEPT_H
#define J2C_EXCEPT_H
#include <setjmp.h>
#include <stdint.h>
#include <stdbool.h>

/* IDs de classe das excecoes da JDK (negativos: nao colidem com os CLSID do jogo). */
enum {
    J2C_EX_Throwable = -100, J2C_EX_Exception = -101, J2C_EX_RuntimeException = -102,
    J2C_EX_IllegalArgumentException = -103, J2C_EX_NumberFormatException = -104,
    J2C_EX_IllegalStateException = -105, J2C_EX_IndexOutOfBoundsException = -106,
    J2C_EX_NullPointerException = -107, J2C_EX_UnsupportedOperationException = -108,
    J2C_EX_ActivityNotFoundException = -109,
    J2C_EX_IOException = -110, J2C_EX_FileNotFoundException = -111, J2C_EX_EOFException = -112,
    J2C_EX_CharacterCodingException = -113, J2C_EX_UnsupportedEncodingException = -114,
    J2C_EX_SocketException = -115,
    J2C_EX_InterruptedException = -120, J2C_EX_IllegalAccessException = -121, J2C_EX_NameNotFoundException = -122,
    J2C_EX_Error = -130, J2C_EX_OutOfMemoryError = -131
};

typedef struct J2CException { int32_t __cls; const char *msg; void *cause; } J2CException;

typedef struct J2CExFrame {
    jmp_buf jb;
    struct J2CExFrame *prev;
    const int32_t *catches; int32_t ncatch;     /* tipos que este try captura */
    void *exc;                                  /* excecao entregue pelo longjmp */
} J2CExFrame;

void  J2C_ex_push(J2CExFrame *f, const int32_t *catches, int32_t n);
void  J2C_ex_pop(J2CExFrame *f);                /* desempilha f (se for o topo desta thread) */
/* Lanca: longjmp ate o try mais interno que captura; devolve false (sem lancar) se ninguem captura. */
bool  J2C_throw(void *exc);
void *J2C_ex_new(int32_t cls, const char *msg);
bool  J2C_ex_is(const void *e, int32_t cls);    /* e instanceof cls (hierarquia da JDK) */
int32_t J2C_ex_parent(int32_t cls);
const char *J2C_ex_name(int32_t cls);
const char *J2C_ex_getMessage(const void *e);
const char *J2C_ex_toString(const void *e);
void  J2C_ex_printStackTrace(const void *e);
/* Throwable.getStackTrace(): o C nao tem a pilha; devolve um array J2C com 1 elemento NULL. */
void **J2C_ex_stackTrace(const void *e);
/* Atalho dos shims: lanca se alguem captura; senao devolve false e o shim segue o caminho antigo. */
#define J2C_THROW_IF_CAUGHT(cls, msg) J2C_throw(J2C_ex_new((cls), (msg)))

/* java.lang.Integer.parseInt etc. com NumberFormatException (base 10, espacos NAO aceitos, como no Java). */
int32_t J2C_parseInt(const char *s);
int32_t J2C_parseIntRadix(const char *s, int32_t radix);
int64_t J2C_parseLong(const char *s);
float   J2C_parseFloat(const char *s);
double  J2C_parseDouble(const char *s);
#endif
