/* j2c v4: Palette (de Palette.java) */
#ifndef J2C_PALETTE_H
#define J2C_PALETTE_H

typedef struct Palette {
    int32_t __cls;
} Palette;

extern const char * Palette_TAG;
extern bool Palette_mshow3;
extern AtomicReferenceArray * Palette_slot;
extern bool Palette_z2;
extern bool Palette_first;
extern Gate * Palette_gate;

void Palette___init(Palette *self);
Palette *Palette_new(void);
void Palette_await(void);
void Palette_load(Context * context, const char * prefix, int32_t * i, int32_t i2);
void Palette_complete(int32_t * slots, const char * result);
void Palette__clinit(void);
#endif
