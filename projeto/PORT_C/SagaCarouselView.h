/* j2c v4: SagaCarouselView (de SagaCarouselView.java) */
#ifndef J2C_SAGACAROUSELVIEW_H
#define J2C_SAGACAROUSELVIEW_H

typedef struct SagaCarouselView {
    int32_t __cls;
    OnSagaClickListener * sagaListener;
    OnEpisodeClickListener * episodeListener;
    float offset;
    J2CList * sagas;
    J2CList * episodes;
    float lastX;
} SagaCarouselView;


void SagaCarouselView___init(SagaCarouselView *self, Context * c);
SagaCarouselView *SagaCarouselView_new(Context * c);
int32_t SagaCarouselView_getChildDrawingOrder(SagaCarouselView *self, int32_t childCount, int32_t i);
void SagaCarouselView_setOnSagaClickListener(SagaCarouselView *self, OnSagaClickListener * l);
void SagaCarouselView_setOnEpisodeClickListener(SagaCarouselView *self, OnEpisodeClickListener * l);
void SagaCarouselView_setSagas(SagaCarouselView *self, J2CList * sagas);
void SagaCarouselView_setEpisodes(SagaCarouselView *self, J2CList * episodes);
void SagaCarouselView_dispatchDraw(SagaCarouselView *self, Canvas * canvas);
bool SagaCarouselView_onTouchEvent(SagaCarouselView *self, MotionEvent * event);
void SagaCarouselView_snapToNearest(SagaCarouselView *self);
Bitmap * SagaCarouselView_load(SagaCarouselView *self, const char * p);
int32_t SagaCarouselView_dp(SagaCarouselView *self, int32_t v);
#endif
