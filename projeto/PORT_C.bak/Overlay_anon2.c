/* j2c v4: Overlay_anon2 */
#include "j2c_all.h"

void Overlay_anon2___init(Overlay_anon2 *self) {
    if (!self) return;
}

Overlay_anon2 *Overlay_anon2_new(Overlay *j2c_outer, Nav * j2c_cap_nav) {
    Overlay_anon2 *self = (Overlay_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(Overlay_anon2));
    if (!self) return NULL;
    self->__cls = Overlay_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->nav = j2c_cap_nav;
    Overlay_anon2___init(self);
    return self;
}

/* parcial: 1 TODO */
bool Overlay_anon2_onGenericMotion(Overlay_anon2 *self, View * v, MotionEvent * ev) {
    if (((((intptr_t)(J2C_TODO("API externa sem esse metodo", "MotionEvent.getSource")) & (intptr_t)(16777232)) == 0) || (MotionEvent_getAction(ev) != 2))) {
        return false;
    }
    float x = MotionEvent_getAxisValue(ev, 15);
    float y = MotionEvent_getAxisValue(ev, 16);
    if ((x == 0.0f)) {
        (x = MotionEvent_getAxisValue(ev, 0));
    }
    if ((y == 0.0f)) {
        (y = MotionEvent_getAxisValue(ev, 1));
    }
    int32_t hh = ((x < (-0.6f)) ? (-1) : ((x > 0.6f) ? 1 : 0));
    int32_t vv = ((y < (-0.6f)) ? (-1) : ((y > 0.6f) ? 1 : 0));
    if ((hh != self->lastH)) {
        {
        (self->lastH = hh);
        if ((hh < 0)) {
            j2c_virt_onLeft_0((void *)(self->nav));
        } else if ((hh > 0)) {
            j2c_virt_onRight_0((void *)(self->nav));
        }
        }
    }
    if ((vv != self->lastV)) {
        {
        (self->lastV = vv);
        if ((vv < 0)) {
            j2c_virt_onUp_0((void *)(self->nav));
        } else if ((vv > 0)) {
            j2c_virt_onDown_0((void *)(self->nav));
        }
        }
    }
    return true;
}

