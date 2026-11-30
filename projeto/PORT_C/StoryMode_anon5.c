/* j2c v4: StoryMode_anon5 */
#include "j2c_all.h"

void StoryMode_anon5___init(StoryMode_anon5 *self) {
    if (!self) return;
}

StoryMode_anon5 *StoryMode_anon5_new(Handler * j2c_cap_handler, int32_t j2c_cap_startIndex) {
    StoryMode_anon5 *self = (StoryMode_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode_anon5));
    if (!self) return NULL;
    self->__cls = StoryMode_anon5_CLSID;
    self->handler = j2c_cap_handler;
    self->startIndex = j2c_cap_startIndex;
    StoryMode_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void StoryMode_anon5_run(StoryMode_anon5 *self) {
    Handler_post(self->handler, (Runnable)StoryMode_anon5_anon1_run, StoryMode_anon5_anon1_new(self));
}

