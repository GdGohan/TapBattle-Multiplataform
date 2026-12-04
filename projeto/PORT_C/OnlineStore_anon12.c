/* j2c v4: OnlineStore_anon12 */
#include "j2c_all.h"

void OnlineStore_anon12___init(OnlineStore_anon12 *self) {
    if (!self) return;
}

OnlineStore_anon12 *OnlineStore_anon12_new(void) {
    OnlineStore_anon12 *self = (OnlineStore_anon12 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon12));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon12_CLSID;
    OnlineStore_anon12___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon12_run(OnlineStore_anon12 *self) {
    OnlineStore_leaveOnline();
}

