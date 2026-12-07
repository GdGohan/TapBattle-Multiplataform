/* j2c v4: SagaCarouselView_anon3 (de SagaCarouselView.java) */
#ifndef J2C_SAGACAROUSELVIEW_ANON3_H
#define J2C_SAGACAROUSELVIEW_ANON3_H

typedef struct SagaCarouselView_anon3 {
    int32_t __cls;
    SagaCarouselView *j2c_outer;
    J2CList * episodes;
} SagaCarouselView_anon3;


void SagaCarouselView_anon3___init(SagaCarouselView_anon3 *self);
SagaCarouselView_anon3 *SagaCarouselView_anon3_new(SagaCarouselView *j2c_outer, J2CList * j2c_cap_episodes);
void SagaCarouselView_anon3_onClick(SagaCarouselView_anon3 *self, View * v);
#endif
