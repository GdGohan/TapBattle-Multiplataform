/* j2c v4: Picker_anon1 (de ListPicker.java) */
#ifndef J2C_PICKER_ANON1_H
#define J2C_PICKER_ANON1_H

typedef struct Picker_anon1 {
    int32_t __cls;
    Picker *j2c_outer;
} Picker_anon1;


void Picker_anon1___init(Picker_anon1 *self);
Picker_anon1 *Picker_anon1_new(Picker *j2c_outer);
void Picker_anon1_onLeft(Picker_anon1 *self);
void Picker_anon1_onRight(Picker_anon1 *self);
void Picker_anon1_onUp(Picker_anon1 *self);
void Picker_anon1_onDown(Picker_anon1 *self);
void Picker_anon1_onConfirm(Picker_anon1 *self);
void Picker_anon1_onCancel(Picker_anon1 *self);
#endif
