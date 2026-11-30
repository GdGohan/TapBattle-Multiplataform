/* j2c v4: Config_anon3 */
#include "j2c_all.h"

void Config_anon3___init(Config_anon3 *self) {
    if (!self) return;
}

Config_anon3 *Config_anon3_new(Config *j2c_outer, LayoutParams * j2c_cap_params) {
    Config_anon3 *self = (Config_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(Config_anon3));
    if (!self) return NULL;
    self->__cls = Config_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    self->params = j2c_cap_params;
    Config_anon3___init(self);
    return self;
}

/* parcial: 4 TODO */
bool Config_anon3_onTouch(Config_anon3 *self, View * v, MotionEvent * event) {
    switch (MotionEvent_getAction(event)) {
    case 0:
        (self->j2c_outer->dX = (MotionEvent_getRawX(event) - J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin")));
        (self->j2c_outer->dY = (MotionEvent_getRawY(event) - J2C_TODO("campo de objeto externo", "LayoutParams.topMargin")));
        return true;
    case 2:
        (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = ((int32_t)((MotionEvent_getRawX(event) - self->j2c_outer->dX))));
        (J2C_TODO("campo de objeto externo", "LayoutParams.topMargin") = ((int32_t)((MotionEvent_getRawY(event) - self->j2c_outer->dY))));
        View_setLayoutParams(v, self->params);
        return true;
    }
    return false;
}

