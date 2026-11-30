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

/* parcial: 12 TODO */
void StoryMode_anon5_anon1_run(StoryMode_anon5_anon1 *self) {
    (J2C_TODO("campo desconhecido", "currentChar") = J2C_TODO("campo desconhecido", "charId"));
    if ((J2C_TODO("campo desconhecido", "storyDialog") == NULL)) {
        {
        StoryMode_createDialogLayout();
        }
    }
    StoryMode_applyTouchMode(J2C_TODO("campo desconhecido", "storyDialog"), J2C_TODO("campo desconhecido", "nonBlockingTrigger"));
    J2C_TODO("metodo de objeto sem tipo", "show");
    StoryMode_applyFullscreenDialog(J2C_TODO("campo desconhecido", "storyDialog"));
    (J2C_TODO("campo desconhecido", "isVisible") = true);
    (J2C_TODO("campo desconhecido", "currentIndex") = self->j2c_outer->startIndex);
    (J2C_TODO("campo desconhecido", "currentDialog") = (-1));
    (J2C_TODO("campo desconhecido", "currentDialogLimit") = (-1));
    StoryMode_next();
}

