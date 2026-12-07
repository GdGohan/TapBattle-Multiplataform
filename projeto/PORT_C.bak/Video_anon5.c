/* j2c v4: Video_anon5 */
#include "j2c_all.h"

void Video_anon5___init(Video_anon5 *self) {
    if (!self) return;
}

Video_anon5 *Video_anon5_new(int32_t j2c_cap_duration, Handler * j2c_cap_handler) {
    Video_anon5 *self = (Video_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon5));
    if (!self) return NULL;
    self->__cls = Video_anon5_CLSID;
    self->duration = j2c_cap_duration;
    self->handler = j2c_cap_handler;
    Video_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void Video_anon5_run(Video_anon5 *self) {
    Handler_postDelayed(self->handler, (Runnable)Video_anon5_anon1_run, Video_anon5_anon1_new(self), (int64_t)((self->duration * 1000LL)));
}

