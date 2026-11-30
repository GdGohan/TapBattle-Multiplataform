/* j2c v4: TalkingTextPlayer_anon3 */
#include "j2c_all.h"

void TalkingTextPlayer_anon3___init(TalkingTextPlayer_anon3 *self) {
    if (!self) return;
}

TalkingTextPlayer_anon3 *TalkingTextPlayer_anon3_new(const char * j2c_cap_pack, int32_t j2c_cap_session) {
    TalkingTextPlayer_anon3 *self = (TalkingTextPlayer_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(TalkingTextPlayer_anon3));
    if (!self) return NULL;
    self->__cls = TalkingTextPlayer_anon3_CLSID;
    self->pack = J2C_strkeep(j2c_cap_pack);
    self->session = j2c_cap_session;
    TalkingTextPlayer_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void TalkingTextPlayer_anon3_run(TalkingTextPlayer_anon3 *self) {
    if ((TalkingTextPlayer_isTalking && (self->session == TalkingTextPlayer_playbackGeneration))) {
        {
        TalkingTextPlayer_toggleMouth(self->pack);
        }
    }
}

