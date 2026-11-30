/* j2c v4: OnlineStoreActivity_anon4 */
#include "j2c_all.h"

void OnlineStoreActivity_anon4___init(OnlineStoreActivity_anon4 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon4 *OnlineStoreActivity_anon4_new(OnlineStoreActivity *j2c_outer, OnlineChar * j2c_cap_ch, Dialog * j2c_cap_d) {
    OnlineStoreActivity_anon4 *self = (OnlineStoreActivity_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon4));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    self->ch = j2c_cap_ch;
    self->d = j2c_cap_d;
    OnlineStoreActivity_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStoreActivity_anon4_onClick(OnlineStoreActivity_anon4 *self, View * v) {
    OnlineStoreActivity_baixarPacotes(self->j2c_outer, self->ch);
    j2c_virt_dismiss_0((void *)(self->d));
}

