/* j2c v4: StoryMode_anon6 */
#include "j2c_all.h"

void StoryMode_anon6___init(StoryMode_anon6 *self) {
    if (!self) return;
}

StoryMode_anon6 *StoryMode_anon6_new(void) {
    StoryMode_anon6 *self = (StoryMode_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode_anon6));
    if (!self) return NULL;
    self->__cls = StoryMode_anon6_CLSID;
    StoryMode_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void StoryMode_anon6_onClick(StoryMode_anon6 *self, View * v) {
    if ((!StoryMode_nonBlockingTrigger)) {
        StoryMode_next();
    }
}

