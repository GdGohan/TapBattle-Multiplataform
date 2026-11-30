/* j2c v4: Carousel_anon6 (de MenuStage.java) */
#ifndef J2C_CAROUSEL_ANON6_H
#define J2C_CAROUSEL_ANON6_H

typedef struct Carousel_anon6 {
    int32_t __cls;
    Carousel *j2c_outer;
} Carousel_anon6;


void Carousel_anon6___init(Carousel_anon6 *self);
Carousel_anon6 *Carousel_anon6_new(Carousel *j2c_outer);
bool Carousel_anon6_onDown(Carousel_anon6 *self, MotionEvent * e);
bool Carousel_anon6_onFling(Carousel_anon6 *self, MotionEvent * a, MotionEvent * b, float vx, float vy);
#endif
