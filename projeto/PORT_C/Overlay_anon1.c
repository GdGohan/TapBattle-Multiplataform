/* j2c v4: Overlay_anon1 */
#include "j2c_all.h"

void Overlay_anon1___init(Overlay_anon1 *self) {
    if (!self) return;
}

Overlay_anon1 *Overlay_anon1_new(Overlay *j2c_outer, Nav * j2c_cap_nav) {
    Overlay_anon1 *self = (Overlay_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Overlay_anon1));
    if (!self) return NULL;
    self->__cls = Overlay_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->nav = j2c_cap_nav;
    Overlay_anon1___init(self);
    return self;
}

/* parcial: 3 TODO */
bool Overlay_anon1_onKey(Overlay_anon1 *self, View * v, int32_t keyCode, KeyEvent * e) {
    if ((((keyCode == KeyEvent_KEYCODE_VOLUME_UP) || (keyCode == KeyEvent_KEYCODE_VOLUME_DOWN)) || (keyCode == KeyEvent_KEYCODE_VOLUME_MUTE))) {
        return false;
    }
    if ((J2C_TODO("metodo de objeto externo", "KeyEvent.getAction") == KeyEvent_ACTION_UP)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        GamepadInput_onKeyUp(Utility_gamepad, keyCode, e);
        if (Overlay_isCancel(keyCode)) {
            j2c_virt_onCancel_0((void *)(self->nav));
        }
        return true;
        }
    }
    if ((J2C_TODO("metodo de objeto externo", "KeyEvent.getAction") != KeyEvent_ACTION_DOWN)) {
        return true;
    }
    switch (keyCode) {
    case KeyEvent_KEYCODE_DPAD_LEFT:
    case KeyEvent_KEYCODE_BUTTON_L1:
        j2c_virt_onLeft_0((void *)(self->nav));
        break;
    case KeyEvent_KEYCODE_DPAD_RIGHT:
    case KeyEvent_KEYCODE_BUTTON_R1:
        j2c_virt_onRight_0((void *)(self->nav));
        break;
    case KeyEvent_KEYCODE_DPAD_UP:
        j2c_virt_onUp_0((void *)(self->nav));
        break;
    case KeyEvent_KEYCODE_DPAD_DOWN:
        j2c_virt_onDown_0((void *)(self->nav));
        break;
    case KeyEvent_KEYCODE_DPAD_CENTER:
    case KeyEvent_KEYCODE_ENTER:
    case KeyEvent_KEYCODE_NUMPAD_ENTER:
    case KeyEvent_KEYCODE_BUTTON_A:
        if ((J2C_TODO("metodo de objeto externo", "KeyEvent.getRepeatCount") == 0)) {
            j2c_virt_onConfirm_0((void *)(self->nav));
        }
        break;
    default:
        break;
    }
    return true;
}

