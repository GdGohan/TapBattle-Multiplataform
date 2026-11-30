#ifndef BGM_H
#define BGM_H
/* Player de BGM do SoundEffect.java (mp), sobre o MediaPlayer/mixer da camada.
 * Semantica de MPControl(i): se toca, pausa; se nao toca, agenda o start para i segundos depois. */
#include <stdint.h>
#include <stdbool.h>
typedef struct Bgm Bgm;
Bgm *Bgm_new(void);
void Bgm_free(Bgm *b);
bool Bgm_play(Bgm *b, const char *path, bool loop);   /* para o anterior e toca este */
void Bgm_control(Bgm *b, int seconds, uint32_t nowMs); /* MPControl(i) */
/* Sequencia do STOPBGM:1 (SoundEffect.MPControlNonStaticSlow): pausa se toca e, em seguida, MPControl(i). */
void Bgm_stopForVideo(Bgm *b, int seconds, uint32_t nowMs);
void Bgm_update(Bgm *b, uint32_t nowMs);              /* dispara o start agendado */
bool Bgm_isPlaying(const Bgm *b);
#endif
