/* j2c v4: SagaCarouselView_anon2 */
#include "j2c_all.h"

void SagaCarouselView_anon2___init(SagaCarouselView_anon2 *self) {
    if (!self) return;
}

SagaCarouselView_anon2 *SagaCarouselView_anon2_new(SagaCarouselView *j2c_outer, J2CList * j2c_cap_sagas) {
    SagaCarouselView_anon2 *self = (SagaCarouselView_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(SagaCarouselView_anon2));
    if (!self) return NULL;
    self->__cls = SagaCarouselView_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->sagas = j2c_cap_sagas;
    SagaCarouselView_anon2___init(self);
    return self;
}

/* parcial: 1 TODO */
void SagaCarouselView_anon2_onClick(SagaCarouselView_anon2 *self, View * v) {
    int32_t count = J2C_TODO("metodo desconhecido", "getChildCount");
    if ((count == 0)) {
        return;
    }
    int32_t centerIndex = lround(self->j2c_outer->offset);
    (centerIndex = (((centerIndex % count) + count) % count));
    if (((self->j2c_outer->sagaListener != NULL) && (centerIndex < J2CList_size(self->sagas)))) {
        {
        j2c_virt_onSagaClicked_1((void *)(self->j2c_outer->sagaListener), ((Saga *)(J2CList_get(self->sagas, centerIndex))));
        }
    }
}

