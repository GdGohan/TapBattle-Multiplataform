/* j2c v4: MenuKit_anon4 */
#include "j2c_all.h"

void MenuKit_anon4___init(MenuKit_anon4 *self) {
    if (!self) return;
}

MenuKit_anon4 *MenuKit_anon4_new(void) {
    MenuKit_anon4 *self = (MenuKit_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit_anon4));
    if (!self) return NULL;
    self->__cls = MenuKit_anon4_CLSID;
    MenuKit_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t MenuKit_anon4_compare(MenuKit_anon4 *self, File * x, File * y) {
    return MenuKit_naturalCompare(File_getName(x), File_getName(y));
}

