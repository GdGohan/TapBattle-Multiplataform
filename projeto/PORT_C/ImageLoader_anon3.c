/* j2c v4: ImageLoader_anon3 */
#include "j2c_all.h"

void ImageLoader_anon3___init(ImageLoader_anon3 *self) {
    if (!self) return;
}

ImageLoader_anon3 *ImageLoader_anon3_new(ImageLoader *j2c_outer, File * j2c_cap_f) {
    ImageLoader_anon3 *self = (ImageLoader_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(ImageLoader_anon3));
    if (!self) return NULL;
    self->__cls = ImageLoader_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    self->f = j2c_cap_f;
    ImageLoader_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void ImageLoader_anon3_run(ImageLoader_anon3 *self) {
    if ((!self->j2c_outer->closed)) {
        ImageLoader_decodeInto(self->j2c_outer, self->f);
    }
}

