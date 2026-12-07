/* j2c v4: Video_anon1 */
#include "j2c_all.h"

void Video_anon1___init(Video_anon1 *self) {
    if (!self) return;
}

Video_anon1 *Video_anon1_new(Context * j2c_cap_context, Handler * j2c_cap_handler, int32_t j2c_cap_i) {
    Video_anon1 *self = (Video_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon1));
    if (!self) return NULL;
    self->__cls = Video_anon1_CLSID;
    self->context = j2c_cap_context;
    self->handler = j2c_cap_handler;
    self->i = j2c_cap_i;
    Video_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Video_anon1_run(Video_anon1 *self) {
    Handler_post(self->handler, (Runnable)Video_anon1_anon1_run, Video_anon1_anon1_new(self));
}

