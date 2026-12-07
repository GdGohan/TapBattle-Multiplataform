/* j2c v4: OnlineStoreActivity_anon7 */
#include "j2c_all.h"

void OnlineStoreActivity_anon7___init(OnlineStoreActivity_anon7 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon7 *OnlineStoreActivity_anon7_new(OnlineStoreActivity *j2c_outer, DeleteCallback * j2c_cap_callback) {
    OnlineStoreActivity_anon7 *self = (OnlineStoreActivity_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon7));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon7_CLSID;
    self->j2c_outer = j2c_outer;
    self->callback = j2c_cap_callback;
    OnlineStoreActivity_anon7___init(self);
    return self;
}

/* parcial: 1 TODO */
void OnlineStoreActivity_anon7_run(OnlineStoreActivity_anon7 *self) {
    J2C_TODO("metodo desconhecido", "runOnUiThread");
}

