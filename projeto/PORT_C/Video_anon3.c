/* j2c v4: Video_anon3 */
#include "j2c_all.h"

void Video_anon3___init(Video_anon3 *self) {
    if (!self) return;
}

Video_anon3 *Video_anon3_new(Dialog * j2c_cap_dialog, int32_t j2c_cap_duration, Handler * j2c_cap_handler) {
    Video_anon3 *self = (Video_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon3));
    if (!self) return NULL;
    self->__cls = Video_anon3_CLSID;
    self->dialog = j2c_cap_dialog;
    self->duration = j2c_cap_duration;
    self->handler = j2c_cap_handler;
    Video_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void Video_anon3_run(Video_anon3 *self) {
    Handler_postDelayed(self->handler, (Runnable)Video_anon3_anon1_run, Video_anon3_anon1_new(self), (int64_t)((self->duration * 1000LL)));
}

