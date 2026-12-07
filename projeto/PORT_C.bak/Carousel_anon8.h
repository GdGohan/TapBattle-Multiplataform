/* j2c v4: Carousel_anon8 (de MenuStage.java) */
#ifndef J2C_CAROUSEL_ANON8_H
#define J2C_CAROUSEL_ANON8_H

typedef struct Carousel_anon8 {
    int32_t __cls;
    Carousel *j2c_outer;
    bool animate;
    int32_t mine;
} Carousel_anon8;


void Carousel_anon8___init(Carousel_anon8 *self);
Carousel_anon8 *Carousel_anon8_new(Carousel *j2c_outer, bool j2c_cap_animate, int32_t j2c_cap_mine);
void Carousel_anon8_onLoaded(Carousel_anon8 *self, File * file, Bitmap * bmp);
#endif
