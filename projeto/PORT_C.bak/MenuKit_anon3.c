/* j2c v4: MenuKit_anon3 */
#include "j2c_all.h"

void MenuKit_anon3___init(MenuKit_anon3 *self) {
    if (!self) return;
}

MenuKit_anon3 *MenuKit_anon3_new(void) {
    MenuKit_anon3 *self = (MenuKit_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit_anon3));
    if (!self) return NULL;
    self->__cls = MenuKit_anon3_CLSID;
    MenuKit_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
bool MenuKit_anon3_onError(MenuKit_anon3 *self, MediaPlayer * mp, int32_t what, int32_t extra) {
    MediaPlayer_release(mp);
    return true;
}

