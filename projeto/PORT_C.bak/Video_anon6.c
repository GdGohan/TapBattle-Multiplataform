/* j2c v4: Video_anon6 */
#include "j2c_all.h"

void Video_anon6___init(Video_anon6 *self) {
    if (!self) return;
}

Video_anon6 *Video_anon6_new(Context * j2c_cap_context, Handler * j2c_cap_handler, int32_t j2c_cap_i, const char * j2c_cap_str) {
    Video_anon6 *self = (Video_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon6));
    if (!self) return NULL;
    self->__cls = Video_anon6_CLSID;
    self->context = j2c_cap_context;
    self->handler = j2c_cap_handler;
    self->i = j2c_cap_i;
    self->str = J2C_strkeep(j2c_cap_str);
    Video_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void Video_anon6_run(Video_anon6 *self) {
    Handler_post(self->handler, (Runnable)Video_anon6_anon1_run, Video_anon6_anon1_new(self));
}

