/* j2c v4: StoryMode_anon3 */
#include "j2c_all.h"

void StoryMode_anon3___init(StoryMode_anon3 *self) {
    if (!self) return;
}

StoryMode_anon3 *StoryMode_anon3_new(void) {
    StoryMode_anon3 *self = (StoryMode_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode_anon3));
    if (!self) return NULL;
    self->__cls = StoryMode_anon3_CLSID;
    StoryMode_anon3___init(self);
    return self;
}

/* parcial: 1 TODO */
bool StoryMode_anon3_onKey(StoryMode_anon3 *self, DialogInterface * dialog, int32_t keyCode, KeyEvent * event) {
    if ((keyCode != KeyEvent_KEYCODE_BACK)) {
        return false;
    }
    if ((J2C_TODO("metodo de objeto externo", "KeyEvent.getAction") == KeyEvent_ACTION_UP)) {
        StoryMode_onMenuBack();
    }
    return true;
}

