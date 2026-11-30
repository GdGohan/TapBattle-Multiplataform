/* j2c v4: ImageLoader */
#include "j2c_all.h"

void ImageLoader___init(ImageLoader *self, Context * c) {
    if (!self) return;
    DisplayMetrics * dm = J2C_TODO("metodo de objeto sem tipo", "getDisplayMetrics");
    (self->w = fmax(J2C_TODO("campo de objeto externo", "DisplayMetrics.widthPixels"), J2C_TODO("campo de objeto externo", "DisplayMetrics.heightPixels")));
    (self->h = fmin(J2C_TODO("campo de objeto externo", "DisplayMetrics.widthPixels"), J2C_TODO("campo de objeto externo", "DisplayMetrics.heightPixels")));
    int32_t bytes = ((int32_t)(fmax((8LL << 20), ((intptr_t)(J2C_TODO("metodo de objeto sem tipo", "maxMemory")) / (intptr_t)(10)))));
    (self->cache = ImageLoader_anon1_new(self));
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
    return ((f == NULL) ? NULL : j2c_virt_get_1((void *)(self->cache), File_getAbsolutePath(f)));
}

/* completo: 0 TODO */
void ImageLoader_load(ImageLoader *self, File * f, Callback * cb) {
    if (((f == NULL) || self->closed)) {
        return;
    }
    Bitmap * hit = j2c_virt_get_1((void *)(self->cache), File_getAbsolutePath(f));
    if ((hit != NULL)) {
        {
        j2c_virt_onLoaded_2((void *)(cb), f, hit);
        return;
        }
    }
    ExecutorService_execute(self->pool, (Task)j2c_tramp_Task_run_0, (void *)(ImageLoader_anon2_new(self, cb, f)));
}

/* completo: 0 TODO */
void ImageLoader_prefetch(ImageLoader *self, File * f) {
    if ((((f == NULL) || self->closed) || (j2c_virt_get_1((void *)(self->cache), File_getAbsolutePath(f)) != NULL))) {
        return;
    }
    ExecutorService_execute(self->pool, (Task)j2c_tramp_Task_run_0, (void *)(ImageLoader_anon3_new(self, f)));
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
    (self->closed = true);
    ExecutorService_shutdownNow(self->pool);
    J2C_TODO("metodo de objeto externo", "LruCache.evictAll");
}

