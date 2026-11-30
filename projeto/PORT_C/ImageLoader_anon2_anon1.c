/* j2c v4: ImageLoader_anon2_anon1 */
#include "j2c_all.h"

void ImageLoader_anon2_anon1___init(ImageLoader_anon2_anon1 *self) {
    if (!self) return;
}

ImageLoader_anon2_anon1 *ImageLoader_anon2_anon1_new(ImageLoader_anon2 *j2c_outer, Bitmap * j2c_cap_b) {
    ImageLoader_anon2_anon1 *self = (ImageLoader_anon2_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ImageLoader_anon2_anon1));
    if (!self) return NULL;
    self->__cls = ImageLoader_anon2_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->b = j2c_cap_b;
    ImageLoader_anon2_anon1___init(self);
    return self;
}

/* parcial: 1 TODO */
void ImageLoader_anon2_anon1_run(ImageLoader_anon2_anon1 *self) {
    if ((!J2C_TODO("campo desconhecido", "closed"))) {
        j2c_virt_onLoaded_2((void *)(self->j2c_outer->cb), self->j2c_outer->f, self->b);
    }
}

