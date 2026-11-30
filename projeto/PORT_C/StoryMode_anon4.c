/* j2c v4: StoryMode_anon4 */
#include "j2c_all.h"

void StoryMode_anon4___init(StoryMode_anon4 *self) {
    if (!self) return;
}

StoryMode_anon4 *StoryMode_anon4_new(void) {
    StoryMode_anon4 *self = (StoryMode_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode_anon4));
    if (!self) return NULL;
    self->__cls = StoryMode_anon4_CLSID;
    StoryMode_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void StoryMode_anon4_run(StoryMode_anon4 *self) {
    if (((StoryMode_battleLimit >= 0) && StoryMode_nonBlockingTrigger)) {
        {
        StoryMode_finishBattleDialog();
        }
    }
}

