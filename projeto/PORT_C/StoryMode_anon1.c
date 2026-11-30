/* j2c v4: StoryMode_anon1 */
#include "j2c_all.h"

void StoryMode_anon1___init(StoryMode_anon1 *self) {
    if (!self) return;
}

StoryMode_anon1 *StoryMode_anon1_new(int32_t j2c_cap_charId, int32_t j2c_cap_difficulty, Handler * j2c_cap_handler) {
    StoryMode_anon1 *self = (StoryMode_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode_anon1));
    if (!self) return NULL;
    self->__cls = StoryMode_anon1_CLSID;
    self->charId = j2c_cap_charId;
    self->difficulty = j2c_cap_difficulty;
    self->handler = j2c_cap_handler;
    StoryMode_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void StoryMode_anon1_run(StoryMode_anon1 *self) {
    Handler_post(self->handler, (Runnable)StoryMode_anon1_anon1_run, StoryMode_anon1_anon1_new(self));
}

