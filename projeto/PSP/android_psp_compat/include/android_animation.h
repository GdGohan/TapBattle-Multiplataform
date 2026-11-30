#ifndef ANDROID_ANIMATION_H
#define ANDROID_ANIMATION_H
/* android.animation.* (ValueAnimator, ObjectAnimator, AnimatorSet) e android.view.animation.*
 * (Alpha/Translate/Rotate/AnimationSet + Interpolators). Dirigidos por tempo: Looper_loopOnce() chama
 * Animator_tick() sozinho; para uso manual/teste existe Animator_tickAt(). */

/* ---------------- Interpolators ---------------- */
typedef enum { INTERP_LINEAR, INTERP_ACCELERATE, INTERP_DECELERATE, INTERP_ACCEL_DECEL, INTERP_BOUNCE,
               INTERP_OVERSHOOT, INTERP_ANTICIPATE, INTERP_ANTICIPATE_OVERSHOOT, INTERP_CYCLE } InterpolatorType;
typedef struct { InterpolatorType type; float a, b; } Interpolator;
Interpolator LinearInterpolator_new(void);
Interpolator AccelerateInterpolator_new(float factor);          /* 1.0 = padrao */
Interpolator DecelerateInterpolator_new(float factor);          /* 1.0 = padrao */
Interpolator AccelerateDecelerateInterpolator_new(void);
Interpolator BounceInterpolator_new(void);
Interpolator OvershootInterpolator_new(float tension);          /* 2.0 = padrao */
Interpolator AnticipateInterpolator_new(float tension);         /* 2.0 = padrao */
Interpolator AnticipateOvershootInterpolator_new(float tension);
Interpolator CycleInterpolator_new(float cycles);
float Interpolator_getInterpolation(const Interpolator *i, float t);
/* nome do XMLBattleAnimationEngine: "easeIn","easeOut","easeInOut","bounce","overshoot","linear"/NULL */
Interpolator Interpolator_fromName(const char *name);

/* ---------------- ValueAnimator / ObjectAnimator / AnimatorSet ---------------- */
#define ValueAnimator_INFINITE (-1)
#define ValueAnimator_RESTART 1
#define ValueAnimator_REVERSE 2
typedef struct ValueAnimator ValueAnimator;
typedef void (*AnimatorUpdateListener)(ValueAnimator *a, void *user);       /* getAnimatedValue* disponivel */
typedef struct {
  void (*onAnimationStart)(ValueAnimator *a, void *user);
  void (*onAnimationEnd)(ValueAnimator *a, void *user);
  void (*onAnimationCancel)(ValueAnimator *a, void *user);
  void (*onAnimationRepeat)(ValueAnimator *a, void *user);
} AnimatorListener;
ValueAnimator *ValueAnimator_ofFloat(float from, float to);
ValueAnimator *ValueAnimator_ofInt(int from, int to);
void  ValueAnimator_setDuration(ValueAnimator *a, int64_t ms);
void  ValueAnimator_setStartDelay(ValueAnimator *a, int64_t ms);
void  ValueAnimator_setRepeatCount(ValueAnimator *a, int n);
void  ValueAnimator_setRepeatMode(ValueAnimator *a, int mode);
void  ValueAnimator_setInterpolator(ValueAnimator *a, Interpolator i);
void  ValueAnimator_addUpdateListener(ValueAnimator *a, AnimatorUpdateListener l, void *user);
void  ValueAnimator_addListener(ValueAnimator *a, const AnimatorListener *l, void *user);
void  ValueAnimator_start(ValueAnimator *a);
void  ValueAnimator_startAt(ValueAnimator *a, int64_t nowMs);
void  ValueAnimator_cancel(ValueAnimator *a);
void  ValueAnimator_end(ValueAnimator *a);
bool  ValueAnimator_isRunning(const ValueAnimator *a);
float ValueAnimator_getAnimatedValueFloat(const ValueAnimator *a);
int   ValueAnimator_getAnimatedValueInt(const ValueAnimator *a);
float ValueAnimator_getAnimatedFraction(const ValueAnimator *a);
void  ValueAnimator_free(ValueAnimator *a);                  /* cancela e libera (nao chame dentro de callback do proprio animador) */
/* ObjectAnimator: no lugar da reflexao por nome de propriedade, passa-se um setter. */
typedef void (*FloatSetter)(void *target, float value);
ValueAnimator *ObjectAnimator_ofFloat(void *target, FloatSetter setter, float from, float to);
/* AnimatorSet */
typedef struct AnimatorSet AnimatorSet;
AnimatorSet *AnimatorSet_new(void);
void AnimatorSet_playTogether(AnimatorSet *s, ValueAnimator **anims, int n);
void AnimatorSet_playSequentially(AnimatorSet *s, ValueAnimator **anims, int n);
void AnimatorSet_start(AnimatorSet *s);
void AnimatorSet_cancel(AnimatorSet *s);
void AnimatorSet_free(AnimatorSet *s);

void Animator_tick(void);                  /* usa SystemClock_uptimeMillis() */
void Animator_tickAt(int64_t nowMs);

/* ---------------- android.view.animation.Animation (para sprites, sem View) ----------------
 * Em vez de View.startAnimation(), o jogo guarda o Animation junto do sprite e, a cada frame, chama
 * Animation_getTransformation() e aplica 'alpha' e 'matrix' ao desenhar (Canvas_concat/GL). */
#define Animation_ABSOLUTE 0
#define Animation_RELATIVE_TO_SELF 1
#define Animation_RELATIVE_TO_PARENT 2
typedef struct Animation Animation;
typedef struct { bool applies; float alpha; Matrix matrix; } Transformation;
typedef struct {
  void (*onAnimationStart)(Animation *a, void *user);
  void (*onAnimationEnd)(Animation *a, void *user);
  void (*onAnimationRepeat)(Animation *a, void *user);
} AnimationListener;
Animation *AlphaAnimation_new(float from, float to);
Animation *TranslateAnimation_new(float fromX, float toX, float fromY, float toY);                      /* px absolutos */
Animation *RotateAnimation_new(float fromDeg, float toDeg, int pxType, float px, int pyType, float py);
Animation *AnimationSet_new(bool shareInterpolator);
void Animation_addAnimation(Animation *set, Animation *child);          /* o conjunto assume a posse do filho */
void Animation_setDuration(Animation *a, int64_t ms);
void Animation_setStartOffset(Animation *a, int64_t ms);
void Animation_setFillAfter(Animation *a, bool fill);
void Animation_setFillBefore(Animation *a, bool fill);
void Animation_setRepeatCount(Animation *a, int n);                     /* INFINITE = -1 */
void Animation_setInterpolator(Animation *a, Interpolator i);
void Animation_setAnimationListener(Animation *a, const AnimationListener *l, void *user);
void Animation_start(Animation *a, int64_t nowMs);
void Animation_cancel(Animation *a);
bool Animation_hasEnded(const Animation *a);
/* Calcula a transformacao em 'nowMs' para um alvo de w x h. Retorna true enquanto a animacao ainda nao terminou. */
bool Animation_getTransformation(Animation *a, int64_t nowMs, float w, float h, Transformation *out);
void Animation_free(Animation *a);
#endif
