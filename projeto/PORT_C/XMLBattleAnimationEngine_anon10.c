/* j2c v4: XMLBattleAnimationEngine_anon10 */
#include "j2c_all.h"

void XMLBattleAnimationEngine_anon10___init(XMLBattleAnimationEngine_anon10 *self) {
    if (!self) return;
}

XMLBattleAnimationEngine_anon10 *XMLBattleAnimationEngine_anon10_new(VideoView * j2c_cap_vv) {
    XMLBattleAnimationEngine_anon10 *self = (XMLBattleAnimationEngine_anon10 *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine_anon10));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_anon10_CLSID;
    self->vv = j2c_cap_vv;
    XMLBattleAnimationEngine_anon10___init(self);
    return self;
}

/* parcial: 12 TODO */
void XMLBattleAnimationEngine_anon10_onPrepared(XMLBattleAnimationEngine_anon10 *self, MediaPlayer * vp) {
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
    j2c_virt_start_0((void *)(self->vv));
}

