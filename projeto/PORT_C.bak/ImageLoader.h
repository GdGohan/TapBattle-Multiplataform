/* j2c v4: ImageLoader (de MenuKit.java) */
#ifndef J2C_IMAGELOADER_H
#define J2C_IMAGELOADER_H

typedef struct ImageLoader {
    int32_t __cls;
    int32_t w;
    int32_t h;
    LruCache * cache;
    ExecutorService * pool;
    bool closed;
} ImageLoader;


void ImageLoader___init(ImageLoader *self, Context * c);
ImageLoader *ImageLoader_new(Context * c);
Bitmap * ImageLoader_peek(ImageLoader *self, File * f);
void ImageLoader_load(ImageLoader *self, File * f, Callback * cb);
void ImageLoader_prefetch(ImageLoader *self, File * f);
Bitmap * ImageLoader_decodeInto(ImageLoader *self, File * f);
void ImageLoader_close(ImageLoader *self);
#endif
