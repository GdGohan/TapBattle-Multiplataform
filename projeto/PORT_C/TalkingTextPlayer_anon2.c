/* j2c v4: TalkingTextPlayer_anon2 */
#include "j2c_all.h"

void TalkingTextPlayer_anon2___init(TalkingTextPlayer_anon2 *self) {
    if (!self) return;
}

TalkingTextPlayer_anon2 *TalkingTextPlayer_anon2_new(const char * j2c_cap_pack, J2CList * j2c_cap_sequence, int32_t j2c_cap_session) {
    TalkingTextPlayer_anon2 *self = (TalkingTextPlayer_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(TalkingTextPlayer_anon2));
    if (!self) return NULL;
    self->__cls = TalkingTextPlayer_anon2_CLSID;
    self->pack = J2C_strkeep(j2c_cap_pack);
    self->sequence = j2c_cap_sequence;
    self->session = j2c_cap_session;
    TalkingTextPlayer_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
bool TalkingTextPlayer_anon2_onError(TalkingTextPlayer_anon2 *self, MediaPlayer * mp, int32_t what, int32_t extra) {
    TalkingTextPlayer_releasePlayer(mp);
    if ((((self->session == TalkingTextPlayer_playbackGeneration) && TalkingTextPlayer_isTalking) && (TalkingTextPlayer_currentPlayer == mp))) {
        {
        (TalkingTextPlayer_currentPlayer = NULL);
        TalkingTextPlayer_playNext(self->sequence, self->pack, self->session);
        }
    }
    return true;
}

