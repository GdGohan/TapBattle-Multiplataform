/* j2c v4: OnlineStoreActivity_anon5_anon1 */
#include "j2c_all.h"

void OnlineStoreActivity_anon5_anon1___init(OnlineStoreActivity_anon5_anon1 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon5_anon1 *OnlineStoreActivity_anon5_anon1_new(OnlineStoreActivity_anon5 *j2c_outer, Bitmap * j2c_cap_bmp) {
    OnlineStoreActivity_anon5_anon1 *self = (OnlineStoreActivity_anon5_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon5_anon1));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon5_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->bmp = j2c_cap_bmp;
    OnlineStoreActivity_anon5_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStoreActivity_anon5_anon1_run(OnlineStoreActivity_anon5_anon1 *self) {
    ImageView_setImageBitmap(self->j2c_outer->iv, self->bmp);
}

