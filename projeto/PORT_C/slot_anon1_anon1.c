/* j2c v4: slot_anon1_anon1 */
#include "j2c_all.h"

void slot_anon1_anon1___init(slot_anon1_anon1 *self) {
    if (!self) return;
}

slot_anon1_anon1 *slot_anon1_anon1_new(slot_anon1 *j2c_outer) {
    slot_anon1_anon1 *self = (slot_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(slot_anon1_anon1));
    if (!self) return NULL;
    self->__cls = slot_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    slot_anon1_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void slot_anon1_anon1_onPick(slot_anon1_anon1 *self, int32_t index) {
    (TCBManajer_slotprefix = J2C_strkeep(((const char *)(J2CList_get(self->j2c_outer->prefixes, index)))));
    (TCBManajer_slotpath = J2C_strkeep(J2C_concat(J2C_concat("slots/char", Utility_InttoString(2, self->j2c_outer->charId)), "/")));
    slot_complete();
}

/* completo: 0 TODO */
void slot_anon1_anon1_onCancel(slot_anon1_anon1 *self) {
    slot_complete();
}

