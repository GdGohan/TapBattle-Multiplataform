/* j2c v4: Palette_anon1 (de Palette.java) */
#ifndef J2C_PALETTE_ANON1_H
#define J2C_PALETTE_ANON1_H

typedef struct Palette_anon1 {
    int32_t __cls;
    Context * context;
    int32_t * i;
    J2CList * labels;
    const char * title;
    J2CList * values;
} Palette_anon1;


void Palette_anon1___init(Palette_anon1 *self);
Palette_anon1 *Palette_anon1_new(Context * j2c_cap_context, int32_t * j2c_cap_i, J2CList * j2c_cap_labels, const char * j2c_cap_title, J2CList * j2c_cap_values);
void Palette_anon1_run(Palette_anon1 *self);
#endif
