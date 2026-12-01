/* j2c v4: OnlineStoreActivity_anon6_anon1_anon1 */
#include "j2c_all.h"

void OnlineStoreActivity_anon6_anon1_anon1___init(OnlineStoreActivity_anon6_anon1_anon1 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon6_anon1_anon1 *OnlineStoreActivity_anon6_anon1_anon1_new(OnlineStoreActivity_anon6_anon1 *j2c_outer) {
    OnlineStoreActivity_anon6_anon1_anon1 *self = (OnlineStoreActivity_anon6_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon6_anon1_anon1));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon6_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineStoreActivity_anon6_anon1_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStoreActivity_anon6_anon1_anon1_run(OnlineStoreActivity_anon6_anon1_anon1 *self) {
    if ((self->j2c_outer->j2c_outer->callback != NULL)) {
        j2c_virt_onResult_1((void *)(self->j2c_outer->j2c_outer->callback), true);
    }
}

