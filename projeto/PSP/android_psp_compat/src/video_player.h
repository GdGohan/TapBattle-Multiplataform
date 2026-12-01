#ifndef VIDEO_PLAYER_H
#define VIDEO_PLAYER_H
#include <stdint.h>
#include <stdbool.h>
typedef struct VideoPlayer VideoPlayer;
/* Abre o video pedido pelo jogo (ex.: "Story/fhgb.mp4"). NULL se nao houver PMF valido. */
VideoPlayer *VideoPlayer_openGame(const char *gamePath);
void VideoPlayer_update(VideoPlayer *v, uint32_t unusedNowMs);   /* relogio: audio ou parede */
void VideoPlayer_draw(const VideoPlayer *v);
bool VideoPlayer_done(const VideoPlayer *v);
/* Ultimo quadro decodificado (ABGR 480x272) nas plataformas SDL com FFmpeg; NULL no PSP (sceMpeg desenha pelo overlay do GU). */
const uint32_t *VideoPlayer_rgba(const VideoPlayer *v, int *w, int *h);
void VideoPlayer_close(VideoPlayer *v);
#endif
