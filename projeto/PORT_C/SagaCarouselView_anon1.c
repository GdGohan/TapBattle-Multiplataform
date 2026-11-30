/* j2c v4: SagaCarouselView_anon1 */
#include "j2c_all.h"

void SagaCarouselView_anon1___init(SagaCarouselView_anon1 *self) {
    if (!self) return;
}

SagaCarouselView_anon1 *SagaCarouselView_anon1_new(SagaCarouselView *j2c_outer, int32_t j2c_cap_childCount) {
    SagaCarouselView_anon1 *self = (SagaCarouselView_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(SagaCarouselView_anon1));
    if (!self) return NULL;
    self->__cls = SagaCarouselView_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->childCount = j2c_cap_childCount;
    SagaCarouselView_anon1___init(self);
    return self;
}

/* parcial: 1 TODO */
int32_t SagaCarouselView_anon1_compare(SagaCarouselView_anon1 *self, void * a, void * b) {
    float diffA = (J2C_unboxi(a) - self->j2c_outer->offset);
    float diffB = (J2C_unboxi(b) - self->j2c_outer->offset);
    (diffA = fmod((diffA + self->childCount), self->childCount));
    if ((diffA > (self->childCount / 2.0f))) {
        (diffA -= self->childCount);
    }
    (diffB = fmod((diffB + self->childCount), self->childCount));
    if ((diffB > (self->childCount / 2.0f))) {
        (diffB -= self->childCount);
    }
    float distA = fabs(diffA);
    float distB = fabs(diffB);
    return J2C_TODO("Java boxed static API", "Float.compare");
}

