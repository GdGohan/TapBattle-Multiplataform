/* j2c v4: TeamMode_anon1 */
#include "j2c_all.h"

void TeamMode_anon1___init(TeamMode_anon1 *self) {
    if (!self) return;
}

TeamMode_anon1 *TeamMode_anon1_new(void) {
    TeamMode_anon1 *self = (TeamMode_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(TeamMode_anon1));
    if (!self) return NULL;
    self->__cls = TeamMode_anon1_CLSID;
    TeamMode_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void TeamMode_anon1_run(TeamMode_anon1 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ExtraModes_closeDialog();
            TeamMode_buildSizeMenu();
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                (TeamMode_size = 1);
                ExtraModes_done();
            }
        }
    }
}

