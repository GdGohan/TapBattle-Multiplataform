/* j2c v4: OnlineStore_anon9 */
#include "j2c_all.h"

void OnlineStore_anon9___init(OnlineStore_anon9 *self) {
    if (!self) return;
}

OnlineStore_anon9 *OnlineStore_anon9_new(void) {
    OnlineStore_anon9 *self = (OnlineStore_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon9));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon9_CLSID;
    OnlineStore_anon9___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon9_run(OnlineStore_anon9 *self) {
    NetFile_netCancel();
    OnlineStore_showMods();
}

