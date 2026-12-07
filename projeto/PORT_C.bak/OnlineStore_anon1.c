/* j2c v4: OnlineStore_anon1 */
#include "j2c_all.h"

void OnlineStore_anon1___init(OnlineStore_anon1 *self) {
    if (!self) return;
}

OnlineStore_anon1 *OnlineStore_anon1_new(void) {
    OnlineStore_anon1 *self = (OnlineStore_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon1));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon1_CLSID;
    OnlineStore_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon1_run(OnlineStore_anon1 *self) {
    OnlineStore_pollNet();
}

