/* j2c v4: StoryMode_anon5_anon1 */
#include "j2c_all.h"

void StoryMode_anon5_anon1___init(StoryMode_anon5_anon1 *self) {
    if (!self) return;
}

StoryMode_anon5_anon1 *StoryMode_anon5_anon1_new(StoryMode_anon5 *j2c_outer) {
    StoryMode_anon5_anon1 *self = (StoryMode_anon5_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode_anon5_anon1));
    if (!self) return NULL;
    self->__cls = StoryMode_anon5_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    StoryMode_anon5_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void StoryMode_anon5_anon1_run(StoryMode_anon5_anon1 *self) {
    (StoryMode_currentChar = StoryMode_charId);
    if ((StoryMode_storyDialog == NULL)) {
        {
        StoryMode_createDialogLayout();
        }
    }
    StoryMode_applyTouchMode(StoryMode_storyDialog, StoryMode_nonBlockingTrigger);
    Dialog_show(StoryMode_storyDialog);
    StoryMode_applyFullscreenDialog(StoryMode_storyDialog);
    (StoryMode_isVisible = true);
    (StoryMode_currentIndex = self->j2c_outer->startIndex);
    (StoryMode_currentDialog = (-1));
    (StoryMode_currentDialogLimit = (-1));
    StoryMode_next();
}

