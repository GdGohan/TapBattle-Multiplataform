/* j2c v4: ExtraModes_anon3 */
#include "j2c_all.h"

void ExtraModes_anon3___init(ExtraModes_anon3 *self) {
    if (!self) return;
}

ExtraModes_anon3 *ExtraModes_anon3_new(void) {
    ExtraModes_anon3 *self = (ExtraModes_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon3));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon3_CLSID;
    ExtraModes_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon3_run(ExtraModes_anon3 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ExtraModes_closeDialog();
            ExtraModes_buildModeMenu();
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                ExtraModes_done();
            }
        }
    }
}

