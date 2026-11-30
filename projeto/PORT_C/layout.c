/* j2c v4: layout */
#include "j2c_all.h"

int32_t layout_bluetoothsearch;
int32_t layout_chat;
int32_t layout_main;
void layout___init(layout *self) {
    if (!self) return;
}

layout *layout_new(void) {
    layout *self = (layout *)J2C_OBJECT_CALLOC(1, sizeof(layout));
    if (!self) return NULL;
    self->__cls = layout_CLSID;
    layout___init(self);
    return self;
}

void layout__clinit(void) {
    layout_bluetoothsearch = 2130968576;
    layout_chat = 2130968577;
    layout_main = 2130968578;
}

