/* j2c v4: OnlineStore_anon13 */
#include "j2c_all.h"

void OnlineStore_anon13___init(OnlineStore_anon13 *self) {
    if (!self) return;
}

OnlineStore_anon13 *OnlineStore_anon13_new(void) {
    OnlineStore_anon13 *self = (OnlineStore_anon13 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon13));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon13_CLSID;
    OnlineStore_anon13___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon13_run(OnlineStore_anon13 *self) {
    OnlineStore_leaveOnline();
}

