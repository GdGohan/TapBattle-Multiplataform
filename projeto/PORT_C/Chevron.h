/* j2c v4: Chevron (de MenuKit.java) */
#ifndef J2C_CHEVRON_H
#define J2C_CHEVRON_H

typedef struct Chevron {
    int32_t __cls;
    Paint * glow;
    Paint * core;
    bool right;
} Chevron;


void Chevron___init(Chevron *self, Context * c, bool right);
Chevron *Chevron_new(Context * c, bool right);
void Chevron_onDraw(Chevron *self, Canvas * cv);
#endif
