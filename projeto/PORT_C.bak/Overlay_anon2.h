/* j2c v4: Overlay_anon2 (de MenuKit.java) */
#ifndef J2C_OVERLAY_ANON2_H
#define J2C_OVERLAY_ANON2_H

typedef struct Overlay_anon2 {
    int32_t __cls;
    Overlay *j2c_outer;
    int32_t lastH;
    int32_t lastV;
    Nav * nav;
} Overlay_anon2;


void Overlay_anon2___init(Overlay_anon2 *self);
Overlay_anon2 *Overlay_anon2_new(Overlay *j2c_outer, Nav * j2c_cap_nav);
bool Overlay_anon2_onGenericMotion(Overlay_anon2 *self, View * v, MotionEvent * ev);
#endif
