/* j2c v4: MenuBase */
#include "j2c_all.h"

void MenuBase___init(MenuBase *self) {
    if (!self) return;
}

MenuBase *MenuBase_new(void) {
    MenuBase *self = (MenuBase *)J2C_OBJECT_CALLOC(1, sizeof(MenuBase));
    if (!self) return NULL;
    self->__cls = MenuBase_CLSID;
    MenuBase___init(self);
    return self;
}

