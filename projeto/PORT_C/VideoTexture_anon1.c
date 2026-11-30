/* j2c v4: VideoTexture_anon1 */
#include "j2c_all.h"

void VideoTexture_anon1___init(VideoTexture_anon1 *self) {
    if (!self) return;
}

VideoTexture_anon1 *VideoTexture_anon1_new(VideoTexture *j2c_outer) {
    VideoTexture_anon1 *self = (VideoTexture_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(VideoTexture_anon1));
    if (!self) return NULL;
    self->__cls = VideoTexture_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    VideoTexture_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void VideoTexture_anon1_onFrameAvailable(VideoTexture_anon1 *self, SurfaceTexture * st) {
    AtomicInteger_incrementAndGet(self->j2c_outer->pending);
}

