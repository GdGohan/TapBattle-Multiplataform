/* j2c v4: MenuKit_anon6 */
#include "j2c_all.h"

void MenuKit_anon6___init(MenuKit_anon6 *self) {
    if (!self) return;
}

MenuKit_anon6 *MenuKit_anon6_new(Runnable * j2c_cap_onClick) {
    MenuKit_anon6 *self = (MenuKit_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit_anon6));
    if (!self) return NULL;
    self->__cls = MenuKit_anon6_CLSID;
    self->onClick = j2c_cap_onClick;
    MenuKit_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void MenuKit_anon6_onClick(MenuKit_anon6 *self, View * v) {
    MenuKit_pop(v);
    j2c_virt_run_0((void *)(self->onClick));
}

