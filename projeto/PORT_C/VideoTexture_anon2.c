/* j2c v4: VideoTexture_anon2 */
#include "j2c_all.h"

void VideoTexture_anon2___init(VideoTexture_anon2 *self) {
    if (!self) return;
}

VideoTexture_anon2 *VideoTexture_anon2_new(VideoTexture *j2c_outer) {
    VideoTexture_anon2 *self = (VideoTexture_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(VideoTexture_anon2));
    if (!self) return NULL;
    self->__cls = VideoTexture_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    VideoTexture_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
bool VideoTexture_anon2_onError(VideoTexture_anon2 *self, MediaPlayer * mp, int32_t what, int32_t extra) {
    Log_e(VideoTexture_TAG, J2C_concat(J2C_concat(J2C_concat("MediaPlayer erro what=", Str_valueOfI((int32_t)(what))), " extra="), Str_valueOfI((int32_t)(extra))));
    (self->j2c_outer->failed = true);
    return true;
}

