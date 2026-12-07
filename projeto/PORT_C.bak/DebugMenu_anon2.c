/* j2c v4: DebugMenu_anon2 */
#include "j2c_all.h"

void DebugMenu_anon2___init(DebugMenu_anon2 *self) {
    if (!self) return;
}

DebugMenu_anon2 *DebugMenu_anon2_new(Button * j2c_cap_nd) {
    DebugMenu_anon2 *self = (DebugMenu_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(DebugMenu_anon2));
    if (!self) return NULL;
    self->__cls = DebugMenu_anon2_CLSID;
    self->nd = j2c_cap_nd;
    DebugMenu_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void DebugMenu_anon2_onClick(DebugMenu_anon2 *self, View * v) {
    (NewsData_draw = (!NewsData_draw));
    TextView_setText(self->nd, J2C_concat("News Data: ", Str_valueOfB((bool)(NewsData_draw))));
}

