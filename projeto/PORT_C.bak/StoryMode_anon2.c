/* j2c v4: StoryMode_anon2 */
#include "j2c_all.h"

void StoryMode_anon2___init(StoryMode_anon2 *self) {
    if (!self) return;
}

StoryMode_anon2 *StoryMode_anon2_new(int32_t j2c_cap_difficulty) {
    StoryMode_anon2 *self = (StoryMode_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode_anon2));
    if (!self) return NULL;
    self->__cls = StoryMode_anon2_CLSID;
    self->difficulty = j2c_cap_difficulty;
    StoryMode_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void StoryMode_anon2_onEpisodeClicked(StoryMode_anon2 *self, Episode * ep) {
    (StoryMode_inEpisodeMenu = false);
    (StoryMode_currentEp = ep);
    (StoryMode_selEp = ep);
    (StoryMode_storyStart = ep->storyStart);
    (StoryMode_storyEnd = ep->storyEnd);
    (StoryMode_epiloguePending = false);
    StoryMode_loadScript(StoryMode_currentChar, self->difficulty);
    StoryMode_hideMenuSagas();
    (StoryMode_storyDialog = NULL);
    StoryMode_show();
}

