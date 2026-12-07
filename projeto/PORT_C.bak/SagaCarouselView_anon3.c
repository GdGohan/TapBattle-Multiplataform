/* j2c v4: SagaCarouselView_anon3 */
#include "j2c_all.h"

void SagaCarouselView_anon3___init(SagaCarouselView_anon3 *self) {
    if (!self) return;
}

SagaCarouselView_anon3 *SagaCarouselView_anon3_new(SagaCarouselView *j2c_outer, J2CList * j2c_cap_episodes) {
    SagaCarouselView_anon3 *self = (SagaCarouselView_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(SagaCarouselView_anon3));
    if (!self) return NULL;
    self->__cls = SagaCarouselView_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    self->episodes = j2c_cap_episodes;
    SagaCarouselView_anon3___init(self);
    return self;
}

/* parcial: 1 TODO */
void SagaCarouselView_anon3_onClick(SagaCarouselView_anon3 *self, View * v) {
    int32_t count = J2C_TODO("metodo desconhecido", "getChildCount");
    if ((count == 0)) {
        return;
    }
    int32_t centerIndex = lround(self->j2c_outer->offset);
    (centerIndex = (((centerIndex % count) + count) % count));
    if (((self->j2c_outer->episodeListener != NULL) && (centerIndex < J2CList_size(self->episodes)))) {
        {
        j2c_virt_onEpisodeClicked_1((void *)(self->j2c_outer->episodeListener), ((Episode *)(J2CList_get(self->episodes, centerIndex))));
        }
    }
}

