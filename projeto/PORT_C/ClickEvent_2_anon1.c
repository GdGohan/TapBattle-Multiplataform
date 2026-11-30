/* j2c v4: ClickEvent_2_anon1 */
#include "j2c_all.h"

void ClickEvent_2_anon1___init(ClickEvent_2_anon1 *self) {
    if (!self) return;
}

ClickEvent_2_anon1 *ClickEvent_2_anon1_new(ClickEvent_2 *j2c_outer, CatalogEntry * j2c_cap_ce) {
    ClickEvent_2_anon1 *self = (ClickEvent_2_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ClickEvent_2_anon1));
    if (!self) return NULL;
    self->__cls = ClickEvent_2_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->ce = j2c_cap_ce;
    ClickEvent_2_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void ClickEvent_2_anon1_onClick(ClickEvent_2_anon1 *self, DialogInterface * dialog, int32_t which) {
    if (self->ce->isCard) {
        CharStore_unlockCard(self->j2c_outer->j2c_outer, self->ce);
    } else {
        CharStore_forceUnlock(self->j2c_outer->j2c_outer, self->ce);
    }
}

