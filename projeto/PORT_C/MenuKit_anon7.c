/* j2c v4: MenuKit_anon7 */
#include "j2c_all.h"

void MenuKit_anon7___init(MenuKit_anon7 *self) {
    if (!self) return;
}

MenuKit_anon7 *MenuKit_anon7_new(View * j2c_cap_v) {
    MenuKit_anon7 *self = (MenuKit_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit_anon7));
    if (!self) return NULL;
    self->__cls = MenuKit_anon7_CLSID;
    self->v = j2c_cap_v;
    MenuKit_anon7___init(self);
    return self;
}

/* completo: 0 TODO */
void MenuKit_anon7_run(MenuKit_anon7 *self) {
    ViewAnim_start(ViewAnim_setDuration(ViewAnim_scaleY(ViewAnim_scaleX(View_animate(self->v), 1.0f), 1.0f), 120));
}

