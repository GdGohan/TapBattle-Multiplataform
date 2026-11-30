/* j2c v4: DebugMenu_anon1 */
#include "j2c_all.h"

void DebugMenu_anon1___init(DebugMenu_anon1 *self) {
    if (!self) return;
}

DebugMenu_anon1 *DebugMenu_anon1_new(Button * j2c_cap_nd) {
    DebugMenu_anon1 *self = (DebugMenu_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(DebugMenu_anon1));
    if (!self) return NULL;
    self->__cls = DebugMenu_anon1_CLSID;
    self->nd = j2c_cap_nd;
    DebugMenu_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void DebugMenu_anon1_onClick(DebugMenu_anon1 *self, View * v) {
    (NewsData_draw = (!NewsData_draw));
    TextView_setText(self->nd, J2C_concat("News Data: ", Str_valueOfB((bool)(NewsData_draw))));
}

