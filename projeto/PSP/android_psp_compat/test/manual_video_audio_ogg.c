/* TESTE MANUAL (precisa de /tmp/oggt/005.ogg gerado por: video_converter.py extract-audio 005.webm /tmp/oggt/005.ogg).
 * Toca o OGG pelo MediaPlayer/mixer da camada, renderiza ate o fim e imprime duracao/conclusao. Nao faz parte de `make test`. */
#include "android_psp.h"
#include <stdio.h>
#include <stdlib.h>
static int done; static void on_done(MediaPlayer *m, void *u) { (void)m; (void)u; done++; }
int main(int argc, char **argv) {
  MediaPlayer *mp = MediaPlayer_create(NULL, argc > 1 ? argv[1] : "/tmp/oggt/005.ogg"); if (!mp) { puts("FALHOU abrir"); return 1; }
  MediaPlayer_setOnCompletionListener(mp, on_done, NULL); printf("duracao_ms=%d\n", MediaPlayer_getDuration(mp)); MediaPlayer_start(mp);
  int16_t *buf = malloc(4410 * 4); long total = 0; int guard = 0;
  while (MediaPlayer_isPlaying(mp) && guard++ < 5000) { Audio_render(buf, 4410); total += 4410; Looper_loopOnce(); }
  Looper_loopOnce(); printf("renderizado=%.2f s completou=%d\n", total / 44100.0, done); MediaPlayer_release(mp); free(buf); return done == 1 ? 0 : 1;
}
