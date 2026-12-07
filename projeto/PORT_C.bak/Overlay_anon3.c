/* j2c v4: Overlay_anon3 */
#include "j2c_all.h"

void Overlay_anon3___init(Overlay_anon3 *self) {
    if (!self) return;
}

Overlay_anon3 *Overlay_anon3_new(Overlay *j2c_outer) {
    Overlay_anon3 *self = (Overlay_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(Overlay_anon3));
    if (!self) return NULL;
    self->__cls = Overlay_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    Overlay_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void Overlay_anon3_run(Overlay_anon3 *self) {
    View_requestFocus(self->j2c_outer->root);
}

