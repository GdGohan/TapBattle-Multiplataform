/* j2c v4: Overlay_anon1 (de MenuKit.java) */
#ifndef J2C_OVERLAY_ANON1_H
#define J2C_OVERLAY_ANON1_H

typedef struct Overlay_anon1 {
    int32_t __cls;
    Overlay *j2c_outer;
    Nav * nav;
} Overlay_anon1;


void Overlay_anon1___init(Overlay_anon1 *self);
Overlay_anon1 *Overlay_anon1_new(Overlay *j2c_outer, Nav * j2c_cap_nav);
bool Overlay_anon1_onKey(Overlay_anon1 *self, View * v, int32_t keyCode, KeyEvent * e);
#endif
