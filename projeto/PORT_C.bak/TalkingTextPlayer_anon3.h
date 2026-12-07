/* j2c v4: TalkingTextPlayer_anon3 (de TalkingTextPlayer.java) */
#ifndef J2C_TALKINGTEXTPLAYER_ANON3_H
#define J2C_TALKINGTEXTPLAYER_ANON3_H

typedef struct TalkingTextPlayer_anon3 {
    int32_t __cls;
    const char * pack;
    int32_t session;
} TalkingTextPlayer_anon3;


void TalkingTextPlayer_anon3___init(TalkingTextPlayer_anon3 *self);
TalkingTextPlayer_anon3 *TalkingTextPlayer_anon3_new(const char * j2c_cap_pack, int32_t j2c_cap_session);
void TalkingTextPlayer_anon3_run(TalkingTextPlayer_anon3 *self);
#endif
