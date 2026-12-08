/* j2c v4: ImageLoader */
#include "j2c_all.h"
/* Port: carrega na hora e guarda so a imagem em uso (o Java tem cache e GC). */
static Bitmap *il_cur;

void ImageLoader___init(ImageLoader *self, Context * c) {
    (void)c;
    DisplayMetrics * dm = ap_displayMetrics();
    self->w = J2C_maxI(dm->widthPixels, dm->heightPixels);
    self->h = J2C_minI(dm->widthPixels, dm->heightPixels);
}

ImageLoader *ImageLoader_new(Context * c) {
    ImageLoader *self = (ImageLoader *)J2C_OBJECT_CALLOC(1, sizeof(ImageLoader));
    if (!self) return NULL;
    self->__cls = ImageLoader_CLSID;
    self->pool = Executors_newSingleThreadExecutor();
    ImageLoader___init(self, c);
    return self;
}

/* completo: 0 TODO */
Bitmap * ImageLoader_peek(ImageLoader *self, File * f) {
    (void)self; (void)f;
    return NULL;
}

/* completo: 0 TODO */
void ImageLoader_load(ImageLoader *self, File * f, Callback * cb) {
    if (f == NULL || self->closed) { return; }
    Bitmap * b = MenuKit_decodeSampled(f, self->w, self->h);
    if (b == NULL) { return; }
    Bitmap * old = il_cur;
    il_cur = b;
    j2c_virt_onLoaded_2((void *)(cb), f, b);
    if (old) { Bitmap_recycle(old); }
}

/* completo: 0 TODO */
void ImageLoader_prefetch(ImageLoader *self, File * f) {
    (void)self; (void)f;
}

/* parcial: 1 TODO */
Bitmap * ImageLoader_decodeInto(ImageLoader *self, File * f) {
    Bitmap * b = MenuKit_decodeSampled(f, self->w, self->h);
    if ((b != NULL)) {
        J2C_TODO("metodo de objeto externo", "LruCache.put");
    }
    return b;
}

/* parcial: 1 TODO */
void ImageLoader_close(ImageLoader *self) {
    self->closed = true;
    if (il_cur) { Bitmap_recycle(il_cur); il_cur = NULL; }
}

