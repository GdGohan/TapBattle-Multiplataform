/* Port de Video.java. Replica as condicoes de Video()/VideoBG()/VideoBGSE() e os modos PAUSE 0..3.
 * Divergencias conhecidas (decididas aqui, ver DECISIONS): um gatilho inicia so o PRIMEIRO rule valido
 * (o Java empilhava um overlay por linha); um novo gatilho substitui o video ativo. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "video_player.h"
#include "video_core.h"
#include "game_video.h"

#define GV_MAX_RULES 256
#define GV_LINE 1024

typedef enum { RK_SEPV, RK_BGPV, RK_BGSE } RuleKind;
typedef struct {
  RuleKind kind;
  char bgpv[128];       /* chave BG (texto ate PLAYER:/SEPV:, como no Java) */
  char sepv[32];        /* chave SE */
  char video[256];      /* VIDEO: da linha (sempre lido) */
  int time, pause;
  int hasVideo, hasTime;
  int p, c, b;          /* PLAYER, CPU, BACKNO (-1 = curinga; ausente = -1) */
  int hasPlayer, hasCpu, hasBackno;
  int hasSepvBg;        /* linha BGPV com SEPV: */
  int stopbgm;          /* STOPBGM: (1 = pausa o BGM e agenda o retorno em TIME s) */
} Rule;

struct GameVideo {
  char baseDir[256];
  Rule rules[GV_MAX_RULES]; int nrules;
  VideoPlayer *vp;
  int mode;             /* PAUSE ativo: 0..3 */
  uint32_t deadline;             /* prazo do overlay (VideoTime/VideoTime2) */
  bool hasDeadline;
  bool dialogIsShow;             /* Video.dialogisshow: diálogo de pausa (PAUSE 1/3) ativo */
  bool pauseGm;                  /* Video.pausegm: SE/BG espera o video (SoundEffect.waitVideoPause) */
  uint32_t fsDeadline;           /* VideoTimeFS: limpa pausegm/dialogisshow */
  bool hasFs;
  GvBgmHook bgmHook; void *bgmCtx;
};

/* Java: line.split(start)[1].split(end)[0].trim().replaceAll("\\s+","") */
static bool between(const char *line, const char *start, const char *end, char *out, size_t cap) {
  const char *p = strstr(line, start); if (!p) return false;
  p += strlen(start);
  size_t n = end ? 0 : strlen(p);
  if (end) { const char *q = strstr(p, end); n = q ? (size_t)(q - p) : strlen(p); }
  size_t k = 0;
  for (size_t i = 0; i < n && k + 1 < cap; i++) if (p[i] != ' ' && p[i] != '\t' && p[i] != '\r' && p[i] != '\n') out[k++] = p[i];
  out[k] = 0; return true;
}
static int to_int(const char *s, int *ok) {
  char *end; long v = strtol(s, &end, 10); *ok = (*s && *end == 0); return (int)v;
}
static bool has(const char *s, const char *m) { return strstr(s, m) != NULL; }

/* Converte uma linha em regra (sem filtrar por jogador/fase). */
static bool parse_line(const char *line, Rule *r) {
  memset(r, 0, sizeof *r); r->p = r->c = r->b = -1;
  int ok;
  if (!strncmp(line, "SEPV:", 5)) {
    r->kind = RK_SEPV;
    if (!between(line, "SEPV:", "PLAYER:", r->sepv, sizeof r->sepv)) return false;
  } else if (!strncmp(line, "BGPV:", 5)) {
    r->kind = has(line, "SEPV:") ? RK_BGSE : RK_BGPV;
    r->hasSepvBg = has(line, "SEPV:");
    between(line, "BGPV:", r->kind == RK_BGSE ? "SEPV:" : "PLAYER:", r->bgpv, sizeof r->bgpv);
    if (r->kind == RK_BGSE) between(line, "SEPV:", "PLAYER:", r->sepv, sizeof r->sepv);
  } else return false;

  r->hasVideo = has(line, "VIDEO:"); r->hasTime = has(line, "TIME:");
  r->hasPlayer = has(line, "PLAYER:"); r->hasCpu = has(line, "CPU:"); r->hasBackno = has(line, "BACKNO:");
  if (r->hasVideo && r->hasTime) {
    between(line, "VIDEO:", "TIME:", r->video, sizeof r->video);
    char t[32];
    if (!between(line, "TIME:", "PAUSE:", t, sizeof t)) return false;
    r->time = to_int(t, &ok);
    if (!ok) return false;   /* Java aborta o arquivo aqui; aqui a linha e ignorada (divergencia) */
  } else return false;
  if (r->hasPlayer) { char t[32]; if (between(line, "PLAYER:", "CPU:", t, sizeof t)) { int v = to_int(t, &ok); if (ok) r->p = v; } }
  if (r->hasCpu) { char t[32]; if (between(line, "CPU:", "BACKNO", t, sizeof t)) { int v = to_int(t, &ok); if (ok) r->c = v; } }
  if (r->hasBackno) { char t[32]; if (between(line, "BACKNO:", "VIDEO:", t, sizeof t)) { int v = to_int(t, &ok); if (ok) r->b = v; } }
  if (has(line, "STOPBGM:")) { char t[32]; if (between(line, "STOPBGM:", NULL, t, sizeof t)) r->stopbgm = to_int(t, &ok); }
  if (has(line, "PAUSE:")) { char t[32]; if (between(line, "PAUSE:", "STOPBGM:", t, sizeof t)) r->pause = to_int(t, &ok); else r->pause = -1; }
  else r->pause = -1;
  return true;
}

/* Replica a cadeia de if/else do Java: sem PLAYER/CPU/BACKNO o VIDEO vale sempre;
 * com eles, so vale se PLAYER+CPU+BACKNO estiverem na linha e casarem (-1 = curinga). */
static bool rule_applies(const Rule *r, const GvState *st, char *videoOut, size_t cap) {
  if (r->hasCpu || r->hasBackno) {
    if (!(r->hasPlayer && r->hasCpu && r->hasBackno)) return false;   /* Java: excecao -> "null" */
    bool match = false;
    if (r->p == st->player0) { if (r->c == st->player1) match = (r->b == st->backNo || r->b == -1); }
    else if (r->p == -1) match = (r->b == st->backNo || r->b == -1);
    if (!match) return false;
  }
  snprintf(videoOut, cap, "%s", r->video);
  return r->video[0] != 0;
}

/* Inicia o video (overlay ou dialogo), com prazo TIME segundos. */
static int start_rule(GameVideo *g, const Rule *r, const GvState *st, uint32_t nowMs) {
  if (g->vp) { VideoPlayer_close(g->vp); g->vp = NULL; }
  char name[256];
  if (!rule_applies(r, st, name, sizeof name)) return 0;
  if (r->pause < 0 || r->pause > 3) return 0;   /* sem PAUSE valido nao ha overlay */
  char full[512]; snprintf(full, sizeof full, "%s%s", g->baseDir, name);
  g->vp = VideoPlayer_openGame(full);
  if (!g->vp) return 0;
  g->mode = r->pause;
  g->dialogIsShow = (r->pause == 1 || r->pause == 3);   /* Java: so as ramas PAUSE 1/3 e 0/2 mexem nela */
  g->deadline = nowMs + (uint32_t)r->time * 1000u; g->hasDeadline = true;
  return 1;
}

static void finish(GameVideo *g) {
  if (g->vp) { VideoPlayer_close(g->vp); g->vp = NULL; }
}

void GameVideo_setBgmHook(GameVideo *g, GvBgmHook hook, void *ctx) { if (g) { g->bgmHook = hook; g->bgmCtx = ctx; } }

bool GameVideo_canPlay(const GameVideo *g) { return !g || !(g->dialogIsShow && g->pauseGm); }  /* waitVideoPause */

/* SoundEffect.MPControlNonStatic*: regras cuja chave casa com o gatilho e PAUSE 1/3 ligam pausegm
 * e agendam VideoTimeFS. Ignora jogador/CPU (como o Java). Retorna true se o SE pode tocar agora. */
static bool gate(GameVideo *g, RuleKind kind, const char *key, const char *key2, uint32_t now) {
  for (int i = 0; i < g->nrules; i++) {
    const Rule *r = &g->rules[i];
    if (r->kind != kind) continue;
    bool ok = kind == RK_SEPV ? !strcmp(r->sepv, key) : kind == RK_BGPV ? !strcmp(r->bgpv, key)
                                                      : (!strcmp(r->bgpv, key) && !strcmp(r->sepv, key2));
    if (!ok) continue;
    if (r->stopbgm == 1 && g->bgmHook) g->bgmHook(g->bgmCtx, r->time, now);   /* this.mp.pause() + MPControl(TIME) */
    if (r->pause == 1 || r->pause == 3) {
      g->pauseGm = true;
      g->fsDeadline = now + (uint32_t)r->time * 1000u; g->hasFs = true;
    }
  }
  return GameVideo_canPlay(g);
}

/* ---------- API ---------- */
GameVideo *GameVideo_new(const char *baseDir) {
  GameVideo *g = calloc(1, sizeof *g); if (!g) return NULL;
  snprintf(g->baseDir, sizeof g->baseDir, "%s", baseDir ? baseDir : "");
  return g;
}
void GameVideo_free(GameVideo *g) { if (!g) return; if (g->vp) VideoPlayer_close(g->vp); free(g); }

bool GameVideo_loadText(GameVideo *g, const char *text) {
  if (!g || !text) return false;
  g->nrules = 0;
  const char *p = text;
  char line[GV_LINE];
  while (*p) {
    size_t n = 0; while (p[n] && p[n] != '\n' && n + 1 < sizeof line) n++;
    memcpy(line, p, n); line[n] = 0;
    p += n; if (*p == '\n') p++;
    Rule r;
    if (parse_line(line, &r) && g->nrules < GV_MAX_RULES) g->rules[g->nrules++] = r;
  }
  return true;
}

bool GameVideo_loadFile(GameVideo *g, const char *path) {
  FILE *f = fopen(path, "rb"); if (!f) { g->nrules = 0; return false; }
  fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
  char *buf = malloc((size_t)n + 1); if (!buf) { fclose(f); return false; }
  size_t got = fread(buf, 1, (size_t)n, f); buf[got] = 0; fclose(f);
  bool ok = GameVideo_loadText(g, buf); free(buf); return ok;
}

int GameVideo_rules(const GameVideo *g) { return g ? g->nrules : 0; }

static int trigger_first(GameVideo *g, RuleKind wantKind, const char *key, const char *key2, const GvState *st, uint32_t now) {
  for (int i = 0; i < g->nrules; i++) {
    const Rule *r = &g->rules[i];
    if (r->kind != wantKind) continue;
    bool ok = false;
    if (wantKind == RK_SEPV) ok = !strcmp(r->sepv, key);
    else if (wantKind == RK_BGPV) ok = !strcmp(r->bgpv, key);
    else ok = !strcmp(r->bgpv, key) && !strcmp(r->sepv, key2);
    if (!ok) continue;
    return start_rule(g, r, st, now);
  }
  return 0;
}

int GameVideo_triggerSE(GameVideo *g, int se, const GvState *st, uint32_t now) {
  char k[32]; snprintf(k, sizeof k, "%d", se);
  return g ? trigger_first(g, RK_SEPV, k, NULL, st, now) : 0;
}
int GameVideo_triggerBG(GameVideo *g, const char *bgm, const GvState *st, uint32_t now) {
  return g && bgm ? trigger_first(g, RK_BGPV, bgm, NULL, st, now) : 0;
}
int GameVideo_triggerBGSE(GameVideo *g, const char *bgm, int se, const GvState *st, uint32_t now) {
  char k[32]; snprintf(k, sizeof k, "%d", se);
  return g && bgm ? trigger_first(g, RK_BGSE, bgm, k, st, now) : 0;
}

void GameVideo_update(GameVideo *g, uint32_t nowMs) {
  if (!g) return;
  if (g->hasFs && nowMs >= g->fsDeadline) {                    /* VideoTimeFS */
    g->pauseGm = false; g->dialogIsShow = false; g->hasFs = false;
  }
  if (!g->vp) return;
  VideoPlayer_update(g->vp, nowMs);
  if (VideoPlayer_done(g->vp)) { finish(g); return; }          /* fim do video (onCompletion) */
  if (g->hasDeadline && nowMs >= g->deadline) {                 /* VideoTime/VideoTime2: remove o overlay */
    finish(g); g->hasDeadline = false;                          /* dialogisshow nao muda aqui (como no Java) */
  }
}

void GameVideo_tap(GameVideo *g) {
  if (!g || !g->vp) return;
  if (g->mode == 2) finish(g);                                  /* toque para o video (PAUSE 2) */
  else if (g->mode == 3) { finish(g); g->pauseGm = false; g->dialogIsShow = false; }   /* dismiss (PAUSE 3) */
}

bool GameVideo_beginSE(GameVideo *g, int se, uint32_t now) {
  char k[32]; snprintf(k, sizeof k, "%d", se);
  return g ? gate(g, RK_SEPV, k, NULL, now) : true;
}
bool GameVideo_beginBG(GameVideo *g, const char *bgm, uint32_t now) {
  return g && bgm ? gate(g, RK_BGPV, bgm, NULL, now) : true;
}
bool GameVideo_beginBGSE(GameVideo *g, const char *bgm, int se, uint32_t now) {
  char k[32]; snprintf(k, sizeof k, "%d", se);
  return g && bgm ? gate(g, RK_BGSE, bgm, k, now) : true;
}

void GameVideo_draw(const GameVideo *g) { if (g && g->vp) VideoPlayer_draw(g->vp); }
bool GameVideo_dialogIsShown(const GameVideo *g) { return g && g->dialogIsShow; }
bool GameVideo_pauseGm(const GameVideo *g) { return g && g->pauseGm; }
bool GameVideo_active(const GameVideo *g) { return g && g->vp != NULL; }

/* Equivale a PlaySE2Impl depois de tocar o SE: Video.Video(se) e Video.VideoBGSE(BGSE, SEBG). */
int GameVideo_afterSE(GameVideo *g, int se, const char *bgm, const GvState *st, uint32_t now) {
  int a = GameVideo_triggerSE(g, se, st, now);
  int b = bgm ? GameVideo_triggerBGSE(g, bgm, se, st, now) : 0;
  return a || b;
}

/* Equivale a playBgm: Video.VideoBG(str) e depois Video.VideoBGSE(BGSE, SEBG). */
int GameVideo_afterBG(GameVideo *g, const char *bgm, int seBG, const GvState *st, uint32_t now) {
  int a = GameVideo_triggerBG(g, bgm, st, now);
  int b = GameVideo_triggerBGSE(g, bgm, seBG, st, now);
  return a || b;
}
