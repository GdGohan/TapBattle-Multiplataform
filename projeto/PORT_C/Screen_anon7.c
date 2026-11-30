/* j2c v4: Screen_anon7 */
#include "j2c_all.h"

void Screen_anon7___init(Screen_anon7 *self) {
    if (!self) return;
}

Screen_anon7 *Screen_anon7_new(Screen *j2c_outer) {
    Screen_anon7 *self = (Screen_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon7));
    if (!self) return NULL;
    self->__cls = Screen_anon7_CLSID;
    self->j2c_outer = j2c_outer;
    Screen_anon7___init(self);
    return self;
}

/* parcial: 2 TODO */
void Screen_anon7_onPrepared(Screen_anon7 *self, MediaPlayer * mp) {
    if (((mp != self->j2c_outer->player) || self->j2c_outer->done)) {
        return;
    }
    int32_t d = MediaPlayer_getDuration(mp);
    (self->j2c_outer->previewLen = ((d > 0) ? fmin(J2C_TODO("campo desconhecido", "PREVIEW_MS"), d) : J2C_TODO("campo desconhecido", "PREVIEW_MS")));
    (self->j2c_outer->previewStart = ((d > self->j2c_outer->previewLen) ? fmin(((int32_t)((d * 0.30f))), (d - self->j2c_outer->previewLen)) : 0));
    MediaPlayer_setVolume(mp, 0.0f, 0.0f);
    MediaPlayer_seekTo(mp, self->j2c_outer->previewStart);
}

