/* j2c v4: MenuKit_anon1 */
#include "j2c_all.h"

void MenuKit_anon1___init(MenuKit_anon1 *self) {
    if (!self) return;
}

MenuKit_anon1 *MenuKit_anon1_new(void) {
    MenuKit_anon1 *self = (MenuKit_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit_anon1));
    if (!self) return NULL;
    self->__cls = MenuKit_anon1_CLSID;
    MenuKit_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void MenuKit_anon1_onPrepared(MenuKit_anon1 *self, MediaPlayer * mp) {
    MediaPlayer_start(mp);
}

