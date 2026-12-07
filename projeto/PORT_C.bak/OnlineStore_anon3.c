/* j2c v4: OnlineStore_anon3 */
#include "j2c_all.h"

void OnlineStore_anon3___init(OnlineStore_anon3 *self) {
    if (!self) return;
}

OnlineStore_anon3 *OnlineStore_anon3_new(void) {
    OnlineStore_anon3 *self = (OnlineStore_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon3));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon3_CLSID;
    OnlineStore_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon3_run(OnlineStore_anon3 *self) {
    OnlineStore_message(ExtraModes_tr("Sem conexão com a loja online.", "Could not reach the online store."));
}

