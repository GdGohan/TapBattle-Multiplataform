/* j2c v4: ImageLoader_anon2 */
#include "j2c_all.h"

void ImageLoader_anon2___init(ImageLoader_anon2 *self) {
    if (!self) return;
}

ImageLoader_anon2 *ImageLoader_anon2_new(ImageLoader *j2c_outer, Callback * j2c_cap_cb, File * j2c_cap_f) {
    ImageLoader_anon2 *self = (ImageLoader_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(ImageLoader_anon2));
    if (!self) return NULL;
    self->__cls = ImageLoader_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->cb = j2c_cap_cb;
    self->f = j2c_cap_f;
    ImageLoader_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void ImageLoader_anon2_run(ImageLoader_anon2 *self) {
    Bitmap * b = ImageLoader_decodeInto(self->j2c_outer, self->f);
    if (((b == NULL) || self->j2c_outer->closed)) {
        return;
    }
    Handler_post(MenuKit_ui(), (Runnable)ImageLoader_anon2_anon1_run, ImageLoader_anon2_anon1_new(self, b));
}

