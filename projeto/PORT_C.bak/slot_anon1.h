/* j2c v4: slot_anon1 (de slot.java) */
#ifndef J2C_SLOT_ANON1_H
#define J2C_SLOT_ANON1_H

typedef struct slot_anon1 {
    int32_t __cls;
    int32_t charId;
    Context * context;
    J2CList * labels;
    J2CList * prefixes;
    TCBManajer * tcbm;
} slot_anon1;


void slot_anon1___init(slot_anon1 *self);
slot_anon1 *slot_anon1_new(int32_t j2c_cap_charId, Context * j2c_cap_context, J2CList * j2c_cap_labels, J2CList * j2c_cap_prefixes, TCBManajer * j2c_cap_tcbm);
void slot_anon1_run(slot_anon1 *self);
#endif
