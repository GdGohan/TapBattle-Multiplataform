/* j2c v4: slot_anon1_anon1 (de slot.java) */
#ifndef J2C_SLOT_ANON1_ANON1_H
#define J2C_SLOT_ANON1_ANON1_H

typedef struct slot_anon1_anon1 {
    int32_t __cls;
    slot_anon1 *j2c_outer;
} slot_anon1_anon1;


void slot_anon1_anon1___init(slot_anon1_anon1 *self);
slot_anon1_anon1 *slot_anon1_anon1_new(slot_anon1 *j2c_outer);
void slot_anon1_anon1_onPick(slot_anon1_anon1 *self, int32_t index);
void slot_anon1_anon1_onCancel(slot_anon1_anon1 *self);
#endif
