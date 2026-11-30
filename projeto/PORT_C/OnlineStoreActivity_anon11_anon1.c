/* j2c v4: OnlineStoreActivity_anon11_anon1 */
#include "j2c_all.h"

void OnlineStoreActivity_anon11_anon1___init(OnlineStoreActivity_anon11_anon1 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon11_anon1 *OnlineStoreActivity_anon11_anon1_new(OnlineStoreActivity_anon11 *j2c_outer, Bitmap * j2c_cap_cropped, File * j2c_cap_out) {
    OnlineStoreActivity_anon11_anon1 *self = (OnlineStoreActivity_anon11_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon11_anon1));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon11_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->cropped = j2c_cap_cropped;
    self->out = j2c_cap_out;
    OnlineStoreActivity_anon11_anon1___init(self);
    return self;
}

/* parcial: 1 TODO */
void OnlineStoreActivity_anon11_anon1_onResult(OnlineStoreActivity_anon11_anon1 *self, bool replaced) {
    if (replaced) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        FileOutputStream * fos = FileOutputStream_new(self->out);
        J2C_TODO("API externa sem esse metodo", "Bitmap.compress");
        FileOutputStream_close(fos);
        }
    } else {
        {
        Utility_showToast__1("Operation cancelled");
        }
    }
}

