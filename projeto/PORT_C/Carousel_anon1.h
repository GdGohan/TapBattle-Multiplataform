/* j2c v4: Carousel_anon1 (de MenuStage.java) */
#ifndef J2C_CAROUSEL_ANON1_H
#define J2C_CAROUSEL_ANON1_H

typedef struct Carousel_anon1 {
    int32_t __cls;
    Carousel *j2c_outer;
} Carousel_anon1;


void Carousel_anon1___init(Carousel_anon1 *self);
Carousel_anon1 *Carousel_anon1_new(Carousel *j2c_outer);
void Carousel_anon1_onLeft(Carousel_anon1 *self);
void Carousel_anon1_onRight(Carousel_anon1 *self);
void Carousel_anon1_onConfirm(Carousel_anon1 *self);
void Carousel_anon1_onCancel(Carousel_anon1 *self);
#endif
