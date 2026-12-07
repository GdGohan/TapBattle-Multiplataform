/* j2c v4: slot (de slot.java) */
#ifndef J2C_SLOT_H
#define J2C_SLOT_H

typedef struct slot {
    int32_t __cls;
} slot;

extern const char * slot_TAG;
extern bool slot_mshow3;
extern Gate * slot_gate;

void slot___init(slot *self);
slot *slot_new(void);
void slot_await(void);
bool slot_busy(void);
void slot_slot(Context * context);
void slot_complete(void);
void slot__clinit(void);
#endif
