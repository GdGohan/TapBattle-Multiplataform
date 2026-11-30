/* j2c v4: OnlineStoreActivity_anon11 */
#include "j2c_all.h"

void OnlineStoreActivity_anon11___init(OnlineStoreActivity_anon11 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon11 *OnlineStoreActivity_anon11_new(OnlineStoreActivity *j2c_outer, OnlineChar * j2c_cap_ch, const char * j2c_cap_str) {
    OnlineStoreActivity_anon11 *self = (OnlineStoreActivity_anon11 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon11));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon11_CLSID;
    self->j2c_outer = j2c_outer;
    self->ch = j2c_cap_ch;
    self->str = J2C_strkeep(j2c_cap_str);
    OnlineStoreActivity_anon11___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStoreActivity_anon11_run(OnlineStoreActivity_anon11 *self) {
    OnlineStoreActivity_salvarThumb(self->j2c_outer, self->ch->thumb, self->str);
    int32_t x = self->ch->cropX;
    int32_t y = self->ch->cropY;
    int32_t size = self->ch->cropSize;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * previewFile = File_new2(self->j2c_outer->localStorePath, self->str);
    if ((!File_exists(previewFile))) {
        return;
    }
    Bitmap * original = BitmapFactory_decodeFile(File_getAbsolutePath(previewFile), NULL);
    if ((original == NULL)) {
        return;
    }
    if (((x + size) > Bitmap_getWidth(original))) {
        (size = (Bitmap_getWidth(original) - x));
    }
    if (((y + size) > Bitmap_getHeight(original))) {
        (size = (Bitmap_getHeight(original) - y));
    }
    Bitmap * cropped = Bitmap_createBitmapSub(original, x, y, size, size);
    File * out = File_new2(self->j2c_outer->localStorePath, self->str);
    OnlineStoreActivity_deleteF(self->j2c_outer, out, OnlineStoreActivity_anon11_anon1_new(self, cropped, out));
}

