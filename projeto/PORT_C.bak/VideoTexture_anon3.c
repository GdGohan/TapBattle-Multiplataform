/* j2c v4: VideoTexture_anon3 */
#include "j2c_all.h"

void VideoTexture_anon3___init(VideoTexture_anon3 *self) {
    if (!self) return;
}

VideoTexture_anon3 *VideoTexture_anon3_new(VideoTexture *j2c_outer) {
    VideoTexture_anon3 *self = (VideoTexture_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(VideoTexture_anon3));
    if (!self) return NULL;
    self->__cls = VideoTexture_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    VideoTexture_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void VideoTexture_anon3_onSeekComplete(VideoTexture_anon3 *self, MediaPlayer * mp) {
    (self->j2c_outer->seeking = false);
    VideoLog_log(J2C_concat(J2C_concat(J2C_concat("tex=", Str_valueOfI((int32_t)(self->j2c_outer->targetTexId))), " seekComplete active="), Str_valueOfB((bool)(self->j2c_outer->active))));
    if (((self->j2c_outer->active && (!self->j2c_outer->released)) && (!VideoTexture_appPaused))) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                MediaPlayer_start(mp);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                    void * ignored = j2c_te1;
                    (void)ignored;
                }
            }
        }
        }
    }
}

