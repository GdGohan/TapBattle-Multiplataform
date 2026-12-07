/* j2c v4: OnlineStoreActivity_anon12_anon2 */
#include "j2c_all.h"

void OnlineStoreActivity_anon12_anon2___init(OnlineStoreActivity_anon12_anon2 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon12_anon2 *OnlineStoreActivity_anon12_anon2_new(OnlineStoreActivity_anon12 *j2c_outer) {
    OnlineStoreActivity_anon12_anon2 *self = (OnlineStoreActivity_anon12_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon12_anon2));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon12_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineStoreActivity_anon12_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStoreActivity_anon12_anon2_onClick(OnlineStoreActivity_anon12_anon2 *self, DialogInterface * dialog, int32_t which) {
    if ((self->j2c_outer->onCancel != NULL)) {
        j2c_virt_run_0((void *)(self->j2c_outer->onCancel));
    }
}

