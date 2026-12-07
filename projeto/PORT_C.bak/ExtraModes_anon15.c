/* j2c v4: ExtraModes_anon15 */
#include "j2c_all.h"

void ExtraModes_anon15___init(ExtraModes_anon15 *self) {
    if (!self) return;
}

ExtraModes_anon15 *ExtraModes_anon15_new(const char * j2c_cap_bgm) {
    ExtraModes_anon15 *self = (ExtraModes_anon15 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon15));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon15_CLSID;
    self->bgm = J2C_strkeep(j2c_cap_bgm);
    ExtraModes_anon15___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon15_run(ExtraModes_anon15 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ExtraModes_closeDialog();
            ExtraModes_startIntroMusic(self->bgm);
            ExtraModes_showSlide();
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                ExtraModes_endIntro();
            }
        }
    }
}

