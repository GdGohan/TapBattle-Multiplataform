/* j2c v4: TalkingTextPlayer_anon1 */
#include "j2c_all.h"

void TalkingTextPlayer_anon1___init(TalkingTextPlayer_anon1 *self) {
    if (!self) return;
}

TalkingTextPlayer_anon1 *TalkingTextPlayer_anon1_new(const char * j2c_cap_pack, J2CList * j2c_cap_sequence, int32_t j2c_cap_session) {
    TalkingTextPlayer_anon1 *self = (TalkingTextPlayer_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(TalkingTextPlayer_anon1));
    if (!self) return NULL;
    self->__cls = TalkingTextPlayer_anon1_CLSID;
    self->pack = J2C_strkeep(j2c_cap_pack);
    self->sequence = j2c_cap_sequence;
    self->session = j2c_cap_session;
    TalkingTextPlayer_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void TalkingTextPlayer_anon1_onCompletion(TalkingTextPlayer_anon1 *self, MediaPlayer * mp) {
    TalkingTextPlayer_releasePlayer(mp);
    if ((((self->session != TalkingTextPlayer_playbackGeneration) || (!TalkingTextPlayer_isTalking)) || (TalkingTextPlayer_currentPlayer != mp))) {
        {
        return;
        }
    }
    (TalkingTextPlayer_currentPlayer = NULL);
    TalkingTextPlayer_playNext(self->sequence, self->pack, self->session);
}

