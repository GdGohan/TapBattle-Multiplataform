/* j2c v4: Screen_anon8 */
#include "j2c_all.h"

void Screen_anon8___init(Screen_anon8 *self) {
    if (!self) return;
}

Screen_anon8 *Screen_anon8_new(Screen *j2c_outer, Track * j2c_cap_t) {
    Screen_anon8 *self = (Screen_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon8));
    if (!self) return NULL;
    self->__cls = Screen_anon8_CLSID;
    self->j2c_outer = j2c_outer;
    self->t = j2c_cap_t;
    Screen_anon8___init(self);
    return self;
}

/* parcial: 2 TODO */
void Screen_anon8_onSeekComplete(Screen_anon8 *self, MediaPlayer * mp) {
    if ((((mp != self->j2c_outer->player) || self->j2c_outer->done) || self->j2c_outer->previewing)) {
        return;
    }
    MediaPlayer_start(mp);
    (self->j2c_outer->previewing = true);
    Screen_setStatus(self->j2c_outer, J2C_concat(MenuKit_tr("Previewing: ", "Ouvindo: "), self->t->name));
    J2C_TODO("metodo inexistente", "TrackAdapter.notifyDataSetChanged");
    Handler_postDelayed(MenuKit_ui(), (Runnable)j2c_tramp_Runnable_run_0, self->j2c_outer->tick, (int64_t)(J2C_TODO("campo desconhecido", "TICK_MS")));
}

