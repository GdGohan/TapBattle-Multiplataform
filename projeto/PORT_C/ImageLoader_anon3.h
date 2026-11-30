/* j2c v4: ImageLoader_anon3 (de MenuKit.java) */
#ifndef J2C_IMAGELOADER_ANON3_H
#define J2C_IMAGELOADER_ANON3_H

typedef struct ImageLoader_anon3 {
    int32_t __cls;
    ImageLoader *j2c_outer;
    File * f;
} ImageLoader_anon3;


void ImageLoader_anon3___init(ImageLoader_anon3 *self);
ImageLoader_anon3 *ImageLoader_anon3_new(ImageLoader *j2c_outer, File * j2c_cap_f);
void ImageLoader_anon3_run(ImageLoader_anon3 *self);
#endif
