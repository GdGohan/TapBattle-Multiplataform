/* j2c v4: Entry_2 */
#include "j2c_all.h"

void Entry_2___init(Entry_2 *self) {
    if (!self) return;
}

Entry_2 *Entry_2_new(void) {
    Entry_2 *self = (Entry_2 *)J2C_OBJECT_CALLOC(1, sizeof(Entry_2));
    if (!self) return NULL;
    self->__cls = Entry_2_CLSID;
    Entry_2___init(self);
    return self;
}

/* completo: 0 TODO */
void Entry_2_dispose(Entry_2 *self, GL10 * gl) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((self->tex != NULL)) {
                AndroidGLTexture_Dispose(self->tex, gl);
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
    (self->tex = NULL);
    (self->data = NULL);
    (self->retryAt = 0LL);
    (self->missing = false);
}

