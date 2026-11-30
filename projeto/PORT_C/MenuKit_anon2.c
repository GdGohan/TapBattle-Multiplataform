/* j2c v4: MenuKit_anon2 */
#include "j2c_all.h"

void MenuKit_anon2___init(MenuKit_anon2 *self) {
    if (!self) return;
}

MenuKit_anon2 *MenuKit_anon2_new(void) {
    MenuKit_anon2 *self = (MenuKit_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit_anon2));
    if (!self) return NULL;
    self->__cls = MenuKit_anon2_CLSID;
    MenuKit_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void MenuKit_anon2_onCompletion(MenuKit_anon2 *self, MediaPlayer * mp) {
    MediaPlayer_release(mp);
}

