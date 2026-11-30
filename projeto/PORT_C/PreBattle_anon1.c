/* j2c v4: PreBattle_anon1 */
#include "j2c_all.h"

void PreBattle_anon1___init(PreBattle_anon1 *self) {
    if (!self) return;
}

PreBattle_anon1 *PreBattle_anon1_new(Context * j2c_cap_ctx, Gate * j2c_cap_gate, float j2c_cap_vol) {
    PreBattle_anon1 *self = (PreBattle_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(PreBattle_anon1));
    if (!self) return NULL;
    self->__cls = PreBattle_anon1_CLSID;
    self->ctx = j2c_cap_ctx;
    self->gate = j2c_cap_gate;
    self->vol = j2c_cap_vol;
    PreBattle_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void PreBattle_anon1_run(PreBattle_anon1 *self) {
    MusicMenu_show(self->ctx, "", self->vol, PreBattle_anon1_anon1_new(self));
}

