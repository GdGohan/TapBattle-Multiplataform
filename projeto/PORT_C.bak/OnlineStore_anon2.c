/* j2c v4: OnlineStore_anon2 */
#include "j2c_all.h"

void OnlineStore_anon2___init(OnlineStore_anon2 *self) {
    if (!self) return;
}

OnlineStore_anon2 *OnlineStore_anon2_new(void) {
    OnlineStore_anon2 *self = (OnlineStore_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon2));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon2_CLSID;
    OnlineStore_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon2_run(OnlineStore_anon2 *self) {
    J2CList_clear(OnlineStore_gotPictures);
    OnlineStore_showMods();
}

