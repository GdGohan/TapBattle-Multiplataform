#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* ======================= Interpolators ======================= */
Interpolator LinearInterpolator_new(void) { return (Interpolator){ INTERP_LINEAR, 0, 0 }; }
Interpolator AccelerateInterpolator_new(float f) { return (Interpolator){ INTERP_ACCELERATE, f > 0 ? f : 1.f, 0 }; }
Interpolator DecelerateInterpolator_new(float f) { return (Interpolator){ INTERP_DECELERATE, f > 0 ? f : 1.f, 0 }; }
Interpolator AccelerateDecelerateInterpolator_new(void) { return (Interpolator){ INTERP_ACCEL_DECEL, 0, 0 }; }
Interpolator BounceInterpolator_new(void) { return (Interpolator){ INTERP_BOUNCE, 0, 0 }; }
Interpolator OvershootInterpolator_new(float t) { return (Interpolator){ INTERP_OVERSHOOT, t, 0 }; }
Interpolator AnticipateInterpolator_new(float t) { return (Interpolator){ INTERP_ANTICIPATE, t, 0 }; }
Interpolator AnticipateOvershootInterpolator_new(float t) { return (Interpolator){ INTERP_ANTICIPATE_OVERSHOOT, t, 1.5f }; }
Interpolator CycleInterpolator_new(float c) { return (Interpolator){ INTERP_CYCLE, c, 0 }; }
static float bnc(float t) { return t * t * 8.f; }
static float aa(float t, float s) { return t * t * ((s + 1) * t - s); }
static float oo(float t, float s) { return t * t * ((s + 1) * t + s); }
float Interpolator_getInterpolation(const Interpolator *i, float t) {
  switch (i->type) {
    case INTERP_ACCELERATE: return i->a == 1.f ? t * t : powf(t, 2.f * i->a);
    case INTERP_DECELERATE: return i->a == 1.f ? 1.f - (1.f - t) * (1.f - t) : 1.f - powf(1.f - t, 2.f * i->a);
    case INTERP_ACCEL_DECEL: return cosf((t + 1.f) * 3.14159265f) / 2.f + 0.5f;
    case INTERP_BOUNCE:
      t *= 1.1226f;
      if (t < 0.3535f) return bnc(t); else if (t < 0.7408f) return bnc(t - 0.54719f) + 0.7f;
      else if (t < 0.9644f) return bnc(t - 0.8526f) + 0.9f; else return bnc(t - 1.0435f) + 0.95f;
    case INTERP_OVERSHOOT: { float x = t - 1.f; return x * x * ((i->a + 1) * x + i->a) + 1.f; }
    case INTERP_ANTICIPATE: return aa(t, i->a);
    case INTERP_ANTICIPATE_OVERSHOOT: { float s = i->a * i->b; return t < 0.5f ? 0.5f * aa(t * 2.f, s) : 0.5f * (oo(t * 2.f - 2.f, s) + 2.f); }
    case INTERP_CYCLE: return sinf(2.f * i->a * 3.14159265f * t);
    default: return t;
  }
}
Interpolator Interpolator_fromName(const char *n) {
  if (!n) return LinearInterpolator_new();
  if (!strcmp(n, "easeIn")) return AccelerateInterpolator_new(1.f);
  if (!strcmp(n, "easeOut")) return DecelerateInterpolator_new(1.f);
  if (!strcmp(n, "easeInOut")) return AccelerateDecelerateInterpolator_new();
  if (!strcmp(n, "bounce")) return BounceInterpolator_new();
  if (!strcmp(n, "overshoot")) return OvershootInterpolator_new(2.f);
  return LinearInterpolator_new();
}

/* ======================= ValueAnimator ======================= */
enum { ST_IDLE, ST_RUNNING, ST_ENDED };
struct ValueAnimator {
  bool isInt; float from, to, value, fraction; int64_t duration, delay, startTime; int repeat, mode, state;
  Interpolator interp;
  AnimatorUpdateListener upd; void *updUser; AnimatorListener lis; void *lisUser; bool hasLis;
  FloatSetter setter; void *target; bool started, inList; int64_t lastIter; struct ValueAnimator *chain;   /* AnimatorSet sequencial */
  struct ValueAnimator *next;
};
static ValueAnimator *g_anims;
ValueAnimator *ValueAnimator_ofFloat(float a, float b) {
  ValueAnimator *v = calloc(1, sizeof *v); if (!v) return NULL;
  v->from = a; v->to = b; v->value = a; v->duration = 300; v->mode = ValueAnimator_RESTART; v->interp = AccelerateDecelerateInterpolator_new(); return v;   /* defaults do Android */
}
ValueAnimator *ValueAnimator_ofInt(int a, int b) { ValueAnimator *v = ValueAnimator_ofFloat((float)a, (float)b); if (v) v->isInt = true; return v; }
ValueAnimator *ObjectAnimator_ofFloat(void *target, FloatSetter s, float a, float b) { ValueAnimator *v = ValueAnimator_ofFloat(a, b); if (v) { v->target = target; v->setter = s; } return v; }
void ValueAnimator_setDuration(ValueAnimator *a, int64_t ms) { a->duration = ms < 0 ? 0 : ms; }
void ValueAnimator_setStartDelay(ValueAnimator *a, int64_t ms) { a->delay = ms < 0 ? 0 : ms; }
void ValueAnimator_setRepeatCount(ValueAnimator *a, int n) { a->repeat = n; }
void ValueAnimator_setRepeatMode(ValueAnimator *a, int m) { a->mode = m; }
void ValueAnimator_setInterpolator(ValueAnimator *a, Interpolator i) { a->interp = i; }
void ValueAnimator_addUpdateListener(ValueAnimator *a, AnimatorUpdateListener l, void *u) { a->upd = l; a->updUser = u; }
void ValueAnimator_addListener(ValueAnimator *a, const AnimatorListener *l, void *u) { a->lis = *l; a->lisUser = u; a->hasLis = true; }
static void list_add(ValueAnimator *a) { if (!a->inList) { a->inList = true; a->next = g_anims; g_anims = a; } }
static void list_del(ValueAnimator *a) {
  if (!a->inList) return; ValueAnimator **pp = &g_anims; while (*pp && *pp != a) pp = &(*pp)->next; if (*pp) *pp = a->next; a->inList = false; a->next = NULL;
}
static void set_fraction(ValueAnimator *a, float f) {
  a->fraction = f; float t = Interpolator_getInterpolation(&a->interp, f); float v = a->from + (a->to - a->from) * t;
  a->value = a->isInt ? floorf(v + 0.5f) : v;
  if (a->setter) a->setter(a->target, a->value);
  if (a->upd) a->upd(a, a->updUser);
}
void ValueAnimator_startAt(ValueAnimator *a, int64_t now) {
  if (a->state == ST_RUNNING) list_del(a);
  a->state = ST_RUNNING; a->startTime = now; a->started = false; a->lastIter = 0; list_add(a);
}
void ValueAnimator_start(ValueAnimator *a) { ValueAnimator_startAt(a, ap_plat_ticks_ms()); }
static void finish(ValueAnimator *a, bool cancel) {
  if (a->state != ST_RUNNING) return;
  list_del(a); a->state = ST_ENDED;
  if (a->hasLis) { if (cancel && a->lis.onAnimationCancel) a->lis.onAnimationCancel(a, a->lisUser); if (a->lis.onAnimationEnd) a->lis.onAnimationEnd(a, a->lisUser); }
  if (!cancel && a->chain) { ValueAnimator *n = a->chain; a->chain = NULL; ValueAnimator_start(n); }
}
void ValueAnimator_cancel(ValueAnimator *a) { if (a->state == ST_RUNNING && !a->started && a->hasLis && a->lis.onAnimationStart) { a->started = true; a->lis.onAnimationStart(a, a->lisUser); } finish(a, true); }
void ValueAnimator_end(ValueAnimator *a) {
  if (a->state != ST_RUNNING) return;
  if (!a->started) { a->started = true; if (a->hasLis && a->lis.onAnimationStart) a->lis.onAnimationStart(a, a->lisUser); }
  bool rev = a->mode == ValueAnimator_REVERSE && a->repeat > 0 && (a->repeat % 2) == 1;      /* ultima iteracao invertida */
  set_fraction(a, rev ? 0.f : 1.f); finish(a, false);
}
bool ValueAnimator_isRunning(const ValueAnimator *a) { return a->state == ST_RUNNING; }
float ValueAnimator_getAnimatedValueFloat(const ValueAnimator *a) { return a->value; }
int ValueAnimator_getAnimatedValueInt(const ValueAnimator *a) { return (int)floorf(a->value + 0.5f); }
float ValueAnimator_getAnimatedFraction(const ValueAnimator *a) { return a->fraction; }
void ValueAnimator_free(ValueAnimator *a) { if (!a) return; list_del(a); free(a); }
static void step(ValueAnimator *a, int64_t now) {
  int64_t el = now - a->startTime - a->delay;
  if (el < 0) return;                                              /* ainda no startDelay */
  if (!a->started) { a->started = true; if (a->hasLis && a->lis.onAnimationStart) a->lis.onAnimationStart(a, a->lisUser); if (a->state != ST_RUNNING) return; }
  if (a->duration == 0) { set_fraction(a, 1.f); finish(a, false); return; }
  int64_t it = el / a->duration; float f = (float)(el - it * a->duration) / (float)a->duration;
  bool last = a->repeat != ValueAnimator_INFINITE && it > a->repeat;
  if (last) { it = a->repeat; f = 1.f; }
  bool back = a->mode == ValueAnimator_REVERSE && (it & 1);
  if (!last && it > a->lastIter) { a->lastIter = it; if (a->hasLis && a->lis.onAnimationRepeat) a->lis.onAnimationRepeat(a, a->lisUser); if (a->state != ST_RUNNING) return; }
  set_fraction(a, back ? 1.f - f : f);
  if (last) finish(a, false);
}
void Animator_tickAt(int64_t now) {
  for (ValueAnimator *a = g_anims, *n; a; a = n) {            /* n guardado: callbacks podem remover 'a' */
    n = a->next; if (a->state == ST_RUNNING) step(a, now);
  }
}
void Animator_tick(void) { if (g_anims) Animator_tickAt(ap_plat_ticks_ms()); }

/* ---- AnimatorSet (sequencial por encadeamento de onEnd; simultaneo = start de todos) ---- */
struct AnimatorSet { ValueAnimator *a[16]; int n; bool seq; int cur; };
AnimatorSet *AnimatorSet_new(void) { return calloc(1, sizeof(AnimatorSet)); }
static void set_add(AnimatorSet *s, ValueAnimator **v, int n, bool seq) { s->n = n > 16 ? 16 : n; memcpy(s->a, v, (size_t)s->n * sizeof *v); s->seq = seq; }
void AnimatorSet_playTogether(AnimatorSet *s, ValueAnimator **v, int n) { set_add(s, v, n, false); }
void AnimatorSet_playSequentially(AnimatorSet *s, ValueAnimator **v, int n) { set_add(s, v, n, true); }
void AnimatorSet_start(AnimatorSet *s) {
  if (!s->n) return;
  if (!s->seq) { for (int i = 0; i < s->n; i++) ValueAnimator_start(s->a[i]); return; }
  for (int i = 0; i < s->n - 1; i++) s->a[i]->chain = s->a[i + 1];        /* nao mexe nos listeners do usuario */
  s->cur = 0; ValueAnimator_start(s->a[0]);
}
void AnimatorSet_cancel(AnimatorSet *s) { for (int i = 0; i < s->n; i++) s->a[i]->chain = NULL; for (int i = 0; i < s->n; i++) ValueAnimator_cancel(s->a[i]); }
void AnimatorSet_free(AnimatorSet *s) { free(s); }

/* ======================= android.view.animation.Animation ======================= */
enum { AK_ALPHA, AK_TRANSLATE, AK_ROTATE, AK_SET };
struct Animation {
  int kind; float f0, f1, f2, f3; int pxT, pyT; float px, py;
  int64_t duration, offset, startTime; bool started, ended, cancelled, fillAfter, fillBefore, hasInterp, share, evtStart;
  Interpolator interp; int repeatCount, repeated;
  AnimationListener lis; void *lisUser; bool hasLis;
  Animation *child[8]; int nchild;
};
static Animation *anim_new(int kind) {
  Animation *a = calloc(1, sizeof *a); if (!a) return NULL; a->kind = kind; a->fillBefore = true; a->interp = LinearInterpolator_new(); return a;
}
Animation *AlphaAnimation_new(float f, float t) { Animation *a = anim_new(AK_ALPHA); if (a) { a->f0 = f; a->f1 = t; } return a; }
Animation *TranslateAnimation_new(float fx, float tx, float fy, float ty) { Animation *a = anim_new(AK_TRANSLATE); if (a) { a->f0 = fx; a->f1 = tx; a->f2 = fy; a->f3 = ty; } return a; }
Animation *RotateAnimation_new(float f, float t, int pxT, float px, int pyT, float py) {
  Animation *a = anim_new(AK_ROTATE); if (a) { a->f0 = f; a->f1 = t; a->pxT = pxT; a->px = px; a->pyT = pyT; a->py = py; } return a;
}
Animation *AnimationSet_new(bool share) { Animation *a = anim_new(AK_SET); if (a) a->share = share; return a; }
void Animation_addAnimation(Animation *s, Animation *c) { if (s && c && s->kind == AK_SET && s->nchild < 8) s->child[s->nchild++] = c; }
void Animation_setDuration(Animation *a, int64_t ms) { a->duration = ms < 0 ? 0 : ms; }
void Animation_setStartOffset(Animation *a, int64_t ms) { a->offset = ms; }
void Animation_setFillAfter(Animation *a, bool f) { a->fillAfter = f; }
void Animation_setFillBefore(Animation *a, bool f) { a->fillBefore = f; }
void Animation_setRepeatCount(Animation *a, int n) { a->repeatCount = n; }
void Animation_setInterpolator(Animation *a, Interpolator i) { a->interp = i; a->hasInterp = true; }
void Animation_setAnimationListener(Animation *a, const AnimationListener *l, void *u) { a->lis = *l; a->lisUser = u; a->hasLis = true; }
void Animation_start(Animation *a, int64_t now) {
  a->startTime = now; a->started = true; a->ended = a->cancelled = a->evtStart = false; a->repeated = 0;
  for (int i = 0; i < a->nchild; i++) Animation_start(a->child[i], now);
}
void Animation_cancel(Animation *a) { a->cancelled = true; for (int i = 0; i < a->nchild; i++) Animation_cancel(a->child[i]); }
bool Animation_hasEnded(const Animation *a) { return a->ended; }
void Animation_free(Animation *a) { if (!a) return; for (int i = 0; i < a->nchild; i++) Animation_free(a->child[i]); free(a); }

static void apply_leaf(const Animation *a, const Interpolator *in, float t, float w, float h, Transformation *o) {
  float k = Interpolator_getInterpolation(in, t);
  switch (a->kind) {
    case AK_ALPHA: o->alpha = a->f0 + (a->f1 - a->f0) * k; break;
    case AK_TRANSLATE: Matrix_reset(&o->matrix); Matrix_preTranslate(&o->matrix, a->f0 + (a->f1 - a->f0) * k, a->f2 + (a->f3 - a->f2) * k); break;
    case AK_ROTATE: {
      float px = a->pxT == Animation_ABSOLUTE ? a->px : a->px * w, py = a->pyT == Animation_ABSOLUTE ? a->py : a->py * h;   /* PARENT == SELF (sem pai) */
      Matrix_reset(&o->matrix); Matrix_preTranslate(&o->matrix, px, py); Matrix_preRotate(&o->matrix, a->f0 + (a->f1 - a->f0) * k); Matrix_preTranslate(&o->matrix, -px, -py); break;
    }
    default: break;
  }
}
static bool anim_eval(Animation *a, int64_t now, float w, float h, Transformation *out, const Interpolator *inherit) {
  if (!a->started) { out->applies = false; return false; }
  if (a->kind == AK_SET) {
    bool more = false; const Interpolator *sh = (a->share && a->hasInterp) ? &a->interp : inherit;
    if (!a->evtStart) { a->evtStart = true; if (a->hasLis && a->lis.onAnimationStart) a->lis.onAnimationStart(a, a->lisUser); }
    for (int i = 0; i < a->nchild; i++) {
      Transformation c; Matrix_reset(&c.matrix); c.alpha = 1.f; c.applies = false;
      if (anim_eval(a->child[i], now, w, h, &c, sh)) more = true;
      if (c.applies) { out->applies = true; out->alpha *= c.alpha; Matrix_postConcat(&out->matrix, &c.matrix); }
    }
    if (!more && !a->ended) { a->ended = true; if (a->hasLis && a->lis.onAnimationEnd) a->lis.onAnimationEnd(a, a->lisUser); }
    return more;
  }
  int64_t begin = a->startTime + a->offset;
  if (!a->evtStart && now >= begin) { a->evtStart = true; if (a->hasLis && a->lis.onAnimationStart) a->lis.onAnimationStart(a, a->lisUser); }
  float n = a->duration > 0 ? (float)(now - begin) / (float)a->duration : (now < begin ? 0.f : 1.f);
  bool expired = n >= 1.f || a->cancelled, more = !expired;
  float c = n < 0 ? 0 : n > 1 ? 1 : n;
  bool before = n < 0, after = expired;
  if ((!before || a->fillBefore) && (!after || a->fillAfter || !a->ended)) {          /* no quadro de expiracao ainda aplica o estado final */
    apply_leaf(a, (a->hasInterp || !inherit) ? &a->interp : inherit, c, w, h, out); out->applies = true;
  }
  if (expired && !a->ended) {
    if (!a->cancelled && (a->repeatCount == ValueAnimator_INFINITE || a->repeated < a->repeatCount)) {
      a->repeated++; a->startTime = now; if (a->hasLis && a->lis.onAnimationRepeat) a->lis.onAnimationRepeat(a, a->lisUser); more = true;
    } else { a->ended = true; if (a->hasLis && a->lis.onAnimationEnd) a->lis.onAnimationEnd(a, a->lisUser); }
  } else if (a->ended) { out->applies = a->fillAfter; if (a->fillAfter) apply_leaf(a, (a->hasInterp || !inherit) ? &a->interp : inherit, 1.f, w, h, out); }
  return more;
}
bool Animation_getTransformation(Animation *a, int64_t now, float w, float h, Transformation *out) {
  out->applies = false; out->alpha = 1.f; Matrix_reset(&out->matrix);
  return anim_eval(a, now, w, h, out, NULL);
}
