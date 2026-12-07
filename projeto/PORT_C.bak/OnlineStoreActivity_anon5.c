/* j2c v4: OnlineStoreActivity_anon5 */
#include "j2c_all.h"

void OnlineStoreActivity_anon5___init(OnlineStoreActivity_anon5 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon5 *OnlineStoreActivity_anon5_new(OnlineStoreActivity *j2c_outer, ImageView * j2c_cap_iv, const char * j2c_cap_url) {
    OnlineStoreActivity_anon5 *self = (OnlineStoreActivity_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon5));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon5_CLSID;
    self->j2c_outer = j2c_outer;
    self->iv = j2c_cap_iv;
    self->url = J2C_strkeep(j2c_cap_url);
    OnlineStoreActivity_anon5___init(self);
    return self;
}

/* parcial: 3 TODO */
void OnlineStoreActivity_anon5_run(OnlineStoreActivity_anon5 *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    InputStream * is = J2C_TODO("metodo de objeto externo", "URL.openStream");
    Bitmap * bmp = BitmapFactory_decodeStream(is, NULL);
    J2C_TODO("metodo desconhecido", "runOnUiThread");
}

