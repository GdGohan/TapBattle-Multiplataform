/* j2c v4: MenuKit_anon5 */
#include "j2c_all.h"

void MenuKit_anon5___init(MenuKit_anon5 *self) {
    if (!self) return;
}

MenuKit_anon5 *MenuKit_anon5_new(Runnable * j2c_cap_onClick) {
    MenuKit_anon5 *self = (MenuKit_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit_anon5));
    if (!self) return NULL;
    self->__cls = MenuKit_anon5_CLSID;
    self->onClick = j2c_cap_onClick;
    MenuKit_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void MenuKit_anon5_onClick(MenuKit_anon5 *self, View * v) {
    MenuKit_pop(v);
    j2c_virt_run_0((void *)(self->onClick));
}

