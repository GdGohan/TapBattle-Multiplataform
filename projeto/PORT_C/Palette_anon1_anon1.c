/* j2c v4: Palette_anon1_anon1 */
#include "j2c_all.h"

void Palette_anon1_anon1___init(Palette_anon1_anon1 *self) {
    if (!self) return;
}

Palette_anon1_anon1 *Palette_anon1_anon1_new(Palette_anon1 *j2c_outer) {
    Palette_anon1_anon1 *self = (Palette_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Palette_anon1_anon1));
    if (!self) return NULL;
    self->__cls = Palette_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    Palette_anon1_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Palette_anon1_anon1_onPick(Palette_anon1_anon1 *self, int32_t index) {
    Palette_complete(self->j2c_outer->i, ((const char *)(J2CList_get(self->j2c_outer->values, index))));
}

/* completo: 0 TODO */
void Palette_anon1_anon1_onCancel(Palette_anon1_anon1 *self) {
    Palette_complete(self->j2c_outer->i, "cancel");
}

