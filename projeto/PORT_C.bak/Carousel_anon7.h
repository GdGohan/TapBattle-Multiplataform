/* j2c v4: Carousel_anon7 (de MenuStage.java) */
#ifndef J2C_CAROUSEL_ANON7_H
#define J2C_CAROUSEL_ANON7_H

typedef struct Carousel_anon7 {
    int32_t __cls;
    Carousel *j2c_outer;
    GestureDetector * swipe;
} Carousel_anon7;


void Carousel_anon7___init(Carousel_anon7 *self);
Carousel_anon7 *Carousel_anon7_new(Carousel *j2c_outer, GestureDetector * j2c_cap_swipe);
bool Carousel_anon7_onTouch(Carousel_anon7 *self, View * v, MotionEvent * ev);
#endif
