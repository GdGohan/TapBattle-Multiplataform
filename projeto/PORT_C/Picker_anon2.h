/* j2c v4: Picker_anon2 (de ListPicker.java) */
#ifndef J2C_PICKER_ANON2_H
#define J2C_PICKER_ANON2_H

typedef struct Picker_anon2 {
    int32_t __cls;
    Picker *j2c_outer;
    int32_t index;
} Picker_anon2;


void Picker_anon2___init(Picker_anon2 *self);
Picker_anon2 *Picker_anon2_new(Picker *j2c_outer, int32_t j2c_cap_index);
void Picker_anon2_onClick(Picker_anon2 *self, View * v);
#endif
