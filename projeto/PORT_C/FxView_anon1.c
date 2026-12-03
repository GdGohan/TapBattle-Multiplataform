/* j2c v4: FxView_anon1 */
#include "j2c_all.h"

void FxView_anon1___init(FxView_anon1 *self) {
    if (!self) return;
}

FxView_anon1 *FxView_anon1_new(FxView *j2c_outer) {
    FxView_anon1 *self = (FxView_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(FxView_anon1));
    if (!self) return NULL;
    self->__cls = FxView_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    FxView_anon1___init(self);
    return self;
}

/* parcial: 2 TODO */
void FxView_anon1_run(FxView_anon1 *self) {
    if ((!self->j2c_outer->running)) {
        return;
    }
    int64_t now = J2C_nanos();
    float dt = ((self->j2c_outer->last == 0) ? 0.016f : fminf(0.05f, ((now - self->j2c_outer->last) / 1e9f)));
    (self->j2c_outer->last = now);
    (self->j2c_outer->t += dt);
    J2C_TODO("metodo desconhecido", "invalidate");
    J2C_TODO("metodo desconhecido", "postOnAnimation");
}

