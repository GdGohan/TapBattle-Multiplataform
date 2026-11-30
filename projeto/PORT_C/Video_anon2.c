/* j2c v4: Video_anon2 */
#include "j2c_all.h"

void Video_anon2___init(Video_anon2 *self) {
    if (!self) return;
}

Video_anon2 *Video_anon2_new(Context * j2c_cap_context, Handler * j2c_cap_handler, const char * j2c_cap_str) {
    Video_anon2 *self = (Video_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon2));
    if (!self) return NULL;
    self->__cls = Video_anon2_CLSID;
    self->context = j2c_cap_context;
    self->handler = j2c_cap_handler;
    self->str = J2C_strkeep(j2c_cap_str);
    Video_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void Video_anon2_run(Video_anon2 *self) {
    Handler_post(self->handler, (Runnable)Video_anon2_anon1_run, Video_anon2_anon1_new(self));
}

