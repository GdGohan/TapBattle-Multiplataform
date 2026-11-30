/* j2c v4: Screen_anon10 */
#include "j2c_all.h"

void Screen_anon10___init(Screen_anon10 *self) {
    if (!self) return;
}

Screen_anon10 *Screen_anon10_new(Screen *j2c_outer, Track * j2c_cap_t) {
    Screen_anon10 *self = (Screen_anon10 *)J2C_OBJECT_CALLOC(1, sizeof(Screen_anon10));
    if (!self) return NULL;
    self->__cls = Screen_anon10_CLSID;
    self->j2c_outer = j2c_outer;
    self->t = j2c_cap_t;
    Screen_anon10___init(self);
    return self;
}

/* parcial: 1 TODO */
bool Screen_anon10_onError(Screen_anon10 *self, MediaPlayer * mp, int32_t what, int32_t extra) {
    if ((mp == self->j2c_outer->player)) {
        {
        Screen_stopPreview(self->j2c_outer);
        Screen_setStatus(self->j2c_outer, J2C_concat(MenuKit_tr("Could not play ", "Não foi possível tocar "), self->t->name));
        J2C_TODO("metodo inexistente", "TrackAdapter.notifyDataSetChanged");
        }
    }
    return true;
}

