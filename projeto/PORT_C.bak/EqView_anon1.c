/* j2c v4: EqView_anon1 */
#include "j2c_all.h"

void EqView_anon1___init(EqView_anon1 *self) {
    if (!self) return;
}

EqView_anon1 *EqView_anon1_new(EqView *j2c_outer) {
    EqView_anon1 *self = (EqView_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(EqView_anon1));
    if (!self) return NULL;
    self->__cls = EqView_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    EqView_anon1___init(self);
    return self;
}

/* parcial: 2 TODO */
void EqView_anon1_run(EqView_anon1 *self) {
    if ((!self->j2c_outer->running)) {
        return;
    }
    (self->j2c_outer->t += 0.016f);
    J2C_TODO("metodo desconhecido", "invalidate");
    J2C_TODO("metodo desconhecido", "postOnAnimation");
}

