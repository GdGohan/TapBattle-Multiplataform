/* j2c v4: OnlineStore_anon11 */
#include "j2c_all.h"

void OnlineStore_anon11___init(OnlineStore_anon11 *self) {
    if (!self) return;
}

OnlineStore_anon11 *OnlineStore_anon11_new(void) {
    OnlineStore_anon11 *self = (OnlineStore_anon11 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon11));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon11_CLSID;
    OnlineStore_anon11___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon11_run(OnlineStore_anon11 *self) {
    OnlineStore_message(ExtraModes_tr("O download falhou. Nada foi instalado.", "Download failed. Nothing was installed."));
}

