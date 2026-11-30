/* j2c v4: Video_anon2_anon1_anon1 */
#include "j2c_all.h"

void Video_anon2_anon1_anon1___init(Video_anon2_anon1_anon1 *self) {
    if (!self) return;
}

Video_anon2_anon1_anon1 *Video_anon2_anon1_anon1_new(Video_anon2_anon1 *j2c_outer, VideoView * j2c_cap_videoView) {
    Video_anon2_anon1_anon1 *self = (Video_anon2_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon2_anon1_anon1));
    if (!self) return NULL;
    self->__cls = Video_anon2_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->videoView = j2c_cap_videoView;
    Video_anon2_anon1_anon1___init(self);
    return self;
}

/* parcial: 12 TODO */
void Video_anon2_anon1_anon1_onPrepared(Video_anon2_anon1_anon1 *self, MediaPlayer * vp) {
    MediaPlayer_setVolume(vp, 1.0f, 1.0f);
    AudioManager * audioManager = ((AudioManager *)(Context_getSystemService(Utility_activ, Context_AUDIO_SERVICE)));
    AudioManager_requestAudioFocus();
    if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= J2C_TODO("campo de objeto sem tipo", "LOLLIPOP"))) {
        {
        MediaPlayer_setAudioAttributes(vp, J2C_TODO("metodo de objeto sem tipo", "build"));
        }
    } else {
        {
        MediaPlayer_setAudioStreamType(vp, AudioManager_STREAM_MUSIC);
        }
    }
    j2c_virt_start_0((void *)(self->videoView));
}

