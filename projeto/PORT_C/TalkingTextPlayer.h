/* j2c v4: TalkingTextPlayer (de TalkingTextPlayer.java) */
#ifndef J2C_TALKINGTEXTPLAYER_H
#define J2C_TALKINGTEXTPLAYER_H

typedef struct TalkingTextPlayer {
    int32_t __cls;
} TalkingTextPlayer;

extern Handler * TalkingTextPlayer_handler;
extern bool TalkingTextPlayer_open;
extern bool TalkingTextPlayer_isTalking;
extern MediaPlayer * TalkingTextPlayer_currentPlayer;
extern int32_t TalkingTextPlayer_playbackGeneration;
extern J2CMap * TalkingTextPlayer_soundFiles;

void TalkingTextPlayer___init(TalkingTextPlayer *self);
TalkingTextPlayer *TalkingTextPlayer_new(void);
void TalkingTextPlayer_loadMouthPack(const char * pack);
void TalkingTextPlayer_play(const char * text, const char * pack);
J2CList * TalkingTextPlayer_buildSequence(const char * text);
void TalkingTextPlayer_playNext(J2CList * sequence, const char * pack, int32_t session);
void TalkingTextPlayer_releasePlayer(MediaPlayer * player);
void TalkingTextPlayer_finish(int32_t session);
void TalkingTextPlayer_stop(void);
void TalkingTextPlayer_toggleMouth(const char * pack);
void TalkingTextPlayer__clinit(void);
#endif
