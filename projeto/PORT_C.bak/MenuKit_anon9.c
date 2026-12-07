/* j2c v4: MenuKit_anon9 */
#include "j2c_all.h"

void MenuKit_anon9___init(MenuKit_anon9 *self) {
    if (!self) return;
}

MenuKit_anon9 *MenuKit_anon9_new(Runnable * j2c_cap_onBack) {
    MenuKit_anon9 *self = (MenuKit_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit_anon9));
    if (!self) return NULL;
    self->__cls = MenuKit_anon9_CLSID;
    self->onBack = j2c_cap_onBack;
    MenuKit_anon9___init(self);
    return self;
}

/* completo: 0 TODO */
void MenuKit_anon9_onClick(MenuKit_anon9 *self, View * v) {
    MenuKit_pop(v);
    j2c_virt_run_0((void *)(self->onBack));
}

