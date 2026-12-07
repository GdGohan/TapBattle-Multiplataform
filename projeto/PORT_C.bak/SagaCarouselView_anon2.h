/* j2c v4: SagaCarouselView_anon2 (de SagaCarouselView.java) */
#ifndef J2C_SAGACAROUSELVIEW_ANON2_H
#define J2C_SAGACAROUSELVIEW_ANON2_H

typedef struct SagaCarouselView_anon2 {
    int32_t __cls;
    SagaCarouselView *j2c_outer;
    J2CList * sagas;
} SagaCarouselView_anon2;


void SagaCarouselView_anon2___init(SagaCarouselView_anon2 *self);
SagaCarouselView_anon2 *SagaCarouselView_anon2_new(SagaCarouselView *j2c_outer, J2CList * j2c_cap_sagas);
void SagaCarouselView_anon2_onClick(SagaCarouselView_anon2 *self, View * v);
#endif
