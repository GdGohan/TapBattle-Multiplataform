/* j2c v4: ImageLoader_anon2 (de MenuKit.java) */
#ifndef J2C_IMAGELOADER_ANON2_H
#define J2C_IMAGELOADER_ANON2_H

typedef struct ImageLoader_anon2 {
    int32_t __cls;
    ImageLoader *j2c_outer;
    Callback * cb;
    File * f;
} ImageLoader_anon2;


void ImageLoader_anon2___init(ImageLoader_anon2 *self);
ImageLoader_anon2 *ImageLoader_anon2_new(ImageLoader *j2c_outer, Callback * j2c_cap_cb, File * j2c_cap_f);
void ImageLoader_anon2_run(ImageLoader_anon2 *self);
#endif
