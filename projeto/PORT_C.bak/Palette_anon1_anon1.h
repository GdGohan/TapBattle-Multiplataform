/* j2c v4: Palette_anon1_anon1 (de Palette.java) */
#ifndef J2C_PALETTE_ANON1_ANON1_H
#define J2C_PALETTE_ANON1_ANON1_H

typedef struct Palette_anon1_anon1 {
    int32_t __cls;
    Palette_anon1 *j2c_outer;
} Palette_anon1_anon1;


void Palette_anon1_anon1___init(Palette_anon1_anon1 *self);
Palette_anon1_anon1 *Palette_anon1_anon1_new(Palette_anon1 *j2c_outer);
void Palette_anon1_anon1_onPick(Palette_anon1_anon1 *self, int32_t index);
void Palette_anon1_anon1_onCancel(Palette_anon1_anon1 *self);
#endif
