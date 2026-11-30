/* j2c v4: TalkingTextPlayer_anon2 (de TalkingTextPlayer.java) */
#ifndef J2C_TALKINGTEXTPLAYER_ANON2_H
#define J2C_TALKINGTEXTPLAYER_ANON2_H

typedef struct TalkingTextPlayer_anon2 {
    int32_t __cls;
    const char * pack;
    J2CList * sequence;
    int32_t session;
} TalkingTextPlayer_anon2;


void TalkingTextPlayer_anon2___init(TalkingTextPlayer_anon2 *self);
TalkingTextPlayer_anon2 *TalkingTextPlayer_anon2_new(const char * j2c_cap_pack, J2CList * j2c_cap_sequence, int32_t j2c_cap_session);
bool TalkingTextPlayer_anon2_onError(TalkingTextPlayer_anon2 *self, MediaPlayer * mp, int32_t what, int32_t extra);
#endif
