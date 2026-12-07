/* j2c v4: Overlay (de MenuKit.java) */
#ifndef J2C_OVERLAY_H
#define J2C_OVERLAY_H

typedef struct Overlay {
    int32_t __cls;
    Activity * activity;
    FrameLayout * root;
    bool shown;
} Overlay;


void Overlay___init(Overlay *self, Activity * a, Nav * nav);
Overlay *Overlay_new(Activity * a, Nav * nav);
Overlay * Overlay_create(Context * ctx, Nav * nav);
bool Overlay_isCancel(int32_t k);
void Overlay_show(Overlay *self);
void Overlay_dismiss(Overlay *self);
#endif
