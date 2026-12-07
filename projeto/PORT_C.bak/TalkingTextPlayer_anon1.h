/* j2c v4: TalkingTextPlayer_anon1 (de TalkingTextPlayer.java) */
#ifndef J2C_TALKINGTEXTPLAYER_ANON1_H
#define J2C_TALKINGTEXTPLAYER_ANON1_H

typedef struct TalkingTextPlayer_anon1 {
    int32_t __cls;
    const char * pack;
    J2CList * sequence;
    int32_t session;
} TalkingTextPlayer_anon1;


void TalkingTextPlayer_anon1___init(TalkingTextPlayer_anon1 *self);
TalkingTextPlayer_anon1 *TalkingTextPlayer_anon1_new(const char * j2c_cap_pack, J2CList * j2c_cap_sequence, int32_t j2c_cap_session);
void TalkingTextPlayer_anon1_onCompletion(TalkingTextPlayer_anon1 *self, MediaPlayer * mp);
#endif
