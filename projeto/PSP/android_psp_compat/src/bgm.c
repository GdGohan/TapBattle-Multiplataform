#include "android_psp.h"
#include "android_media.h"
#include <stdlib.h>
#include "bgm.h"

struct Bgm { MediaPlayer *mp; uint32_t resumeAt; bool hasResume; };

Bgm *Bgm_new(void) { return calloc(1, sizeof(Bgm)); }

void Bgm_free(Bgm *b) { if (!b) return; if (b->mp) { MediaPlayer_stop(b->mp); MediaPlayer_release(b->mp); } free(b); }

bool Bgm_play(Bgm *b, const char *path, bool loop) {
  if (!b || !path) return false;
  if (b->mp) { MediaPlayer_stop(b->mp); MediaPlayer_release(b->mp); b->mp = NULL; }
  b->hasResume = false;
  MediaPlayer *mp = MediaPlayer_create(NULL, path);
  if (!mp) return false;
  MediaPlayer_setLooping(mp, loop);
  MediaPlayer_start(mp);
  b->mp = mp;
  return true;
}

bool Bgm_isPlaying(const Bgm *b) { return b && b->mp && MediaPlayer_isPlaying(b->mp); }

void Bgm_control(Bgm *b, int seconds, uint32_t nowMs) {
  if (!b || !b->mp) return;
  if (MediaPlayer_isPlaying(b->mp)) { MediaPlayer_pause(b->mp); return; }   /* Java: se toca, pausa */
  b->resumeAt = nowMs + (uint32_t)seconds * 1000u; b->hasResume = true;      /* senao: start em i s */
}

void Bgm_update(Bgm *b, uint32_t nowMs) {
  if (!b || !b->hasResume || nowMs < b->resumeAt) return;
  b->hasResume = false;
  if (b->mp && !MediaPlayer_isPlaying(b->mp)) MediaPlayer_start(b->mp);
}

void Bgm_stopForVideo(Bgm *b, int seconds, uint32_t nowMs) {
  if (!b || !b->mp) return;
  if (MediaPlayer_isPlaying(b->mp)) MediaPlayer_pause(b->mp);
  if (!MediaPlayer_isPlaying(b->mp)) Bgm_control(b, seconds, nowMs);
}
