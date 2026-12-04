/* j2c v4: OnlineStore_anon8 */
#include "j2c_all.h"

void OnlineStore_anon8___init(OnlineStore_anon8 *self) {
    if (!self) return;
}

OnlineStore_anon8 *OnlineStore_anon8_new(void) {
    OnlineStore_anon8 *self = (OnlineStore_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon8));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon8_CLSID;
    OnlineStore_anon8___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon8_run(OnlineStore_anon8 *self) {
    NetFile_netCancel();
    OnlineStore_showMods();
}

