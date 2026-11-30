/* j2c v4: StoryMode_anon1_anon1_anon1 */
#include "j2c_all.h"

void StoryMode_anon1_anon1_anon1___init(StoryMode_anon1_anon1_anon1 *self) {
    if (!self) return;
}

StoryMode_anon1_anon1_anon1 *StoryMode_anon1_anon1_anon1_new(StoryMode_anon1_anon1 *j2c_outer, int32_t j2c_cap_diff2) {
    StoryMode_anon1_anon1_anon1 *self = (StoryMode_anon1_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode_anon1_anon1_anon1));
    if (!self) return NULL;
    self->__cls = StoryMode_anon1_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->diff2 = j2c_cap_diff2;
    StoryMode_anon1_anon1_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void StoryMode_anon1_anon1_anon1_onSagaClicked(StoryMode_anon1_anon1_anon1 *self, Saga * saga) {
    StoryMode_showEpisodeMenu(saga, self->diff2);
}

