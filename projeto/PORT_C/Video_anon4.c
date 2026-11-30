/* j2c v4: Video_anon4 */
#include "j2c_all.h"

void Video_anon4___init(Video_anon4 *self) {
    if (!self) return;
}

Video_anon4 *Video_anon4_new(int32_t j2c_cap_duration, Handler * j2c_cap_handler, RelativeLayout * j2c_cap_myLayout, VideoView * j2c_cap_videoView) {
    Video_anon4 *self = (Video_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon4));
    if (!self) return NULL;
    self->__cls = Video_anon4_CLSID;
    self->duration = j2c_cap_duration;
    self->handler = j2c_cap_handler;
    self->myLayout = j2c_cap_myLayout;
    self->videoView = j2c_cap_videoView;
    Video_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void Video_anon4_run(Video_anon4 *self) {
    Handler_postDelayed(self->handler, (Runnable)Video_anon4_anon1_run, Video_anon4_anon1_new(self), (int64_t)((self->duration * 1000LL)));
}

