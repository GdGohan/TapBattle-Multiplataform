/* j2c v4: OnlineStoreActivity_anon3 */
#include "j2c_all.h"

void OnlineStoreActivity_anon3___init(OnlineStoreActivity_anon3 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon3 *OnlineStoreActivity_anon3_new(OnlineStoreActivity *j2c_outer, OnlineChar * j2c_cap_ch) {
    OnlineStoreActivity_anon3 *self = (OnlineStoreActivity_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon3));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    self->ch = j2c_cap_ch;
    OnlineStoreActivity_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStoreActivity_anon3_onClick(OnlineStoreActivity_anon3 *self, View * v) {
    OnlineStoreActivity_abrirDialog(self->j2c_outer, self->ch);
}

