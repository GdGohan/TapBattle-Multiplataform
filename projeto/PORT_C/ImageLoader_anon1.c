/* j2c v4: ImageLoader_anon1 */
#include "j2c_all.h"

void ImageLoader_anon1___init(ImageLoader_anon1 *self) {
    if (!self) return;
}

ImageLoader_anon1 *ImageLoader_anon1_new(ImageLoader *j2c_outer) {
    ImageLoader_anon1 *self = (ImageLoader_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ImageLoader_anon1));
    if (!self) return NULL;
    self->__cls = ImageLoader_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    ImageLoader_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t ImageLoader_anon1_sizeOf(ImageLoader_anon1 *self, const char * key, Bitmap * b) {
    return Bitmap_getByteCount(b);
}

