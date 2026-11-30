#include "android_psp.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; fprintf(stderr, "FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define NEAR(a,b,e) (fabsf((float)(a)-(float)(b)) <= (e))

static AtomicInteger counter; static int order[64], onum;
static void job_count(void *u) { (void)u; AtomicInteger_incrementAndGet(&counter); }
static void job_order(void *u) { ap_plat_lock(); order[onum++] = (int)(intptr_t)u; ap_plat_unlock(); }
static void test_executor(void) {
  ExecutorService *e = Executors_newSingleThreadExecutor();
  for (int i = 0; i < 50; i++) ExecutorService_execute(e, job_order, (void *)(intptr_t)i);
  ExecutorService_shutdown(e); CHECK(ExecutorService_awaitTermination(e, 2000)); CHECK(onum == 50);
  bool inorder = true; for (int i = 0; i < 50; i++) if (order[i] != i) inorder = false; CHECK(inorder);
  CHECK(!ExecutorService_execute(e, job_order, NULL)); ExecutorService_free(e);
  ExecutorService *p = Executors_newFixedThreadPool(4); for (int i = 0; i < 200; i++) ExecutorService_execute(p, job_count, NULL);
  ExecutorService_shutdown(p); CHECK(ExecutorService_awaitTermination(p, 3000)); CHECK(AtomicInteger_get(&counter) == 200); ExecutorService_free(p);
}
static AtomicInteger ticks; static Timer *selfT;
static void tick(void *u) { (void)u; AtomicInteger_incrementAndGet(&ticks); }
static void self_cancel(void *u) { (void)u; tick(NULL); Timer_cancel(selfT); }
static void test_timer(void) {
  Timer *t = Timer_new(); TimerTask k = Timer_scheduleAtFixedRate(t, tick, NULL, 0, 20); Thread_sleep(210);
  int n = AtomicInteger_get(&ticks); CHECK(n >= 8 && n <= 12);
  CHECK(TimerTask_cancel(k)); Thread_sleep(60); int n2 = AtomicInteger_get(&ticks); Thread_sleep(80); CHECK(AtomicInteger_get(&ticks) == n2);
  AtomicInteger_set(&ticks, 0); Timer_schedule(t, tick, NULL, 30); CHECK(AtomicInteger_get(&ticks) == 0); Thread_sleep(90); CHECK(AtomicInteger_get(&ticks) == 1);
  Timer_cancel(t);
  AtomicInteger_set(&ticks, 0); selfT = Timer_new(); Timer_schedule(selfT, self_cancel, NULL, 5); Thread_sleep(80); CHECK(AtomicInteger_get(&ticks) == 1);   /* cancel dentro da tarefa nao trava */
}
typedef struct { int bg_main, prog_main, post_main, pre_main, progs; long result; int cancelled_cb, post_cb; } AT;
static AT at;
static void at_pre(AsyncTask *t, void *u) { (void)t; (void)u; at.pre_main = Thread_isMain(); }
static void *at_bg(AsyncTask *t, void *p, void *u) { (void)u; at.bg_main = Thread_isMain(); for (long i = 1; i <= 3; i++) { AsyncTask_publishProgress(t, (void *)i); Thread_sleep(5); } return (void *)((long)p * 2); }
static void at_prog(AsyncTask *t, void *v, void *u) { (void)t; (void)v; (void)u; at.prog_main = Thread_isMain(); at.progs++; }
static void at_post(AsyncTask *t, void *r, void *u) { (void)t; (void)u; at.post_main = Thread_isMain(); at.result = (long)r; at.post_cb++; }
static void at_canc(AsyncTask *t, void *r, void *u) { (void)t; (void)r; (void)u; at.cancelled_cb++; }
static void *at_slow(AsyncTask *t, void *p, void *u) { (void)t; (void)p; (void)u; Thread_sleep(40); return NULL; }
static void pump(int ms) { for (int i = 0; i < ms; i += 2) { Looper_loopOnce(); Thread_sleep(2); } }
static void test_asynctask(void) {
  Thread_isMain();
  AsyncTaskCallbacks cb = { at_pre, at_bg, at_prog, at_post, at_canc }; AsyncTask *t = AsyncTask_new(&cb, NULL); AsyncTask_execute(t, (void *)21); pump(300);
  CHECK(at.pre_main && !at.bg_main && at.prog_main && at.post_main && at.progs == 3 && at.result == 42 && at.post_cb == 1);
  AsyncTaskCallbacks cb2 = { NULL, at_slow, NULL, at_post, at_canc }; AsyncTask *c = AsyncTask_new(&cb2, NULL); AsyncTask_execute(c, NULL); Thread_sleep(5); CHECK(AsyncTask_cancel(c, true) && AsyncTask_isCancelled(c)); pump(200);
  CHECK(at.cancelled_cb == 1 && at.post_cb == 1);
}
static int cd_ticks, cd_done; static int64_t cd_last;
static void cd_tick(int64_t left, void *u) { (void)u; cd_ticks++; cd_last = left; }
static void cd_fin(void *u) { (void)u; cd_done++; }
static void test_countdown(void) {
  CountDownTimer *c = CountDownTimer_new(150, 40, cd_tick, cd_fin, NULL); CountDownTimer_start(c); pump(400);
  CHECK(cd_done == 1 && cd_ticks >= 3 && cd_ticks <= 5 && cd_last <= 150); CountDownTimer_free(c);
  cd_done = 0; CountDownTimer *d = CountDownTimer_new(500, 50, cd_tick, cd_fin, NULL); CountDownTimer_start(d); pump(40); CountDownTimer_cancel(d); pump(100); CHECK(cd_done == 0); CountDownTimer_free(d);
}
static CountDownLatch *latch; static ReentrantLock *rl; static int shared;
static void lat_job(void *u) { (void)u; Thread_sleep(5); CountDownLatch_countDown(latch); }
static void lock_job(void *u) { (void)u; for (int i = 0; i < 1000; i++) { ReentrantLock_lock(rl); ReentrantLock_lock(rl); shared++; ReentrantLock_unlock(rl); ReentrantLock_unlock(rl); } }
static void test_sync(void) {
  latch = CountDownLatch_new(3); ExecutorService *e = Executors_newFixedThreadPool(3); for (int i = 0; i < 3; i++) ExecutorService_execute(e, lat_job, NULL);
  CHECK(CountDownLatch_await(latch, 2000) && CountDownLatch_getCount(latch) == 0); ExecutorService_free(e); CountDownLatch_free(latch);
  CountDownLatch *never = CountDownLatch_new(1); CHECK(!CountDownLatch_await(never, 20)); CountDownLatch_free(never);
  rl = ReentrantLock_new(); Thread *a = Thread_new(lock_job, NULL), *b = Thread_new(lock_job, NULL); Thread_start(a); Thread_start(b); Thread_join(a); Thread_join(b); CHECK(shared == 2000);
  CHECK(ReentrantLock_tryLock(rl) && ReentrantLock_tryLock(rl)); ReentrantLock_unlock(rl); ReentrantLock_unlock(rl); ReentrantLock_free(rl);
  AtomicBoolean ab = {0}; CHECK(!AtomicBoolean_get(&ab) && AtomicBoolean_compareAndSet(&ab, false, true) && AtomicBoolean_get(&ab) && !AtomicBoolean_compareAndSet(&ab, false, true) && AtomicBoolean_getAndSet(&ab, false));
  AtomicReferenceArray arr; CHECK(AtomicReferenceArray_init(&arr, 31)); AtomicReferenceArray_set(&arr, 5, "x"); CHECK(!strcmp(AtomicReferenceArray_get(&arr, 5), "x") && AtomicReferenceArray_get(&arr, 99) == NULL); AtomicReferenceArray_free(&arr);
}
static int upd, st, en, canc, rep; static float lastv;
static void on_upd(ValueAnimator *a, void *u) { (void)u; upd++; lastv = ValueAnimator_getAnimatedValueFloat(a); }
static void on_st(ValueAnimator *a, void *u) { (void)a; (void)u; st++; }
static void on_en(ValueAnimator *a, void *u) { (void)a; (void)u; en++; }
static void on_ca(ValueAnimator *a, void *u) { (void)a; (void)u; canc++; }
static void on_rp(ValueAnimator *a, void *u) { (void)a; (void)u; rep++; }
static const AnimatorListener LIS = { on_st, on_en, on_ca, on_rp };
static ValueAnimator *mk(float a, float b, int dur) { ValueAnimator *v = ValueAnimator_ofFloat(a, b); ValueAnimator_setDuration(v, dur); ValueAnimator_setInterpolator(v, LinearInterpolator_new()); ValueAnimator_addUpdateListener(v, on_upd, NULL); ValueAnimator_addListener(v, &LIS, NULL); st = en = canc = rep = upd = 0; return v; }
static void test_animators(void) {
  Interpolator in = AccelerateInterpolator_new(1); CHECK(NEAR(Interpolator_getInterpolation(&in, .5f), .25f, 1e-5f));
  in = DecelerateInterpolator_new(1); CHECK(NEAR(Interpolator_getInterpolation(&in, .5f), .75f, 1e-5f));
  in = AccelerateDecelerateInterpolator_new(); CHECK(NEAR(Interpolator_getInterpolation(&in, .5f), .5f, 1e-5f) && NEAR(Interpolator_getInterpolation(&in, 0), 0, 1e-5f) && NEAR(Interpolator_getInterpolation(&in, 1), 1, 1e-5f));
  in = OvershootInterpolator_new(2); CHECK(NEAR(Interpolator_getInterpolation(&in, 1), 1, 1e-5f) && Interpolator_getInterpolation(&in, .7f) > 1.09f);
  in = AnticipateInterpolator_new(2); CHECK(Interpolator_getInterpolation(&in, .2f) < 0);
  in = BounceInterpolator_new(); CHECK(NEAR(Interpolator_getInterpolation(&in, 0), 0, 1e-4f) && NEAR(Interpolator_getInterpolation(&in, 1), 1, 1e-3f));
  in = Interpolator_fromName("easeOut"); CHECK(in.type == INTERP_DECELERATE); in = Interpolator_fromName(NULL); CHECK(in.type == INTERP_LINEAR);
  ValueAnimator *a = mk(0, 100, 1000); ValueAnimator_startAt(a, 0); Animator_tickAt(0); CHECK(st == 1 && ValueAnimator_isRunning(a));
  Animator_tickAt(500); CHECK(NEAR(lastv, 50, .01f)); Animator_tickAt(1000); CHECK(NEAR(lastv, 100, .01f) && !ValueAnimator_isRunning(a) && en == 1); Animator_tickAt(2000); CHECK(en == 1); ValueAnimator_free(a);
  a = mk(0, 100, 100); ValueAnimator_setRepeatCount(a, 1); ValueAnimator_setRepeatMode(a, ValueAnimator_REVERSE); ValueAnimator_startAt(a, 0);
  Animator_tickAt(50); CHECK(NEAR(lastv, 50, .01f)); Animator_tickAt(150); CHECK(NEAR(lastv, 50, .01f) && rep == 1 && ValueAnimator_isRunning(a)); Animator_tickAt(75 + 125); CHECK(NEAR(lastv, 0, .01f) && !ValueAnimator_isRunning(a)); ValueAnimator_free(a);
  a = mk(0, 100, 100); ValueAnimator_setRepeatCount(a, 2); ValueAnimator_startAt(a, 0); Animator_tickAt(50); Animator_tickAt(150); Animator_tickAt(250); Animator_tickAt(350);
  CHECK(rep == 2 && en == 1 && NEAR(lastv, 100, .01f)); ValueAnimator_free(a);
  a = mk(0, 1, 100); ValueAnimator_setRepeatCount(a, ValueAnimator_INFINITE); ValueAnimator_setRepeatMode(a, ValueAnimator_REVERSE); ValueAnimator_startAt(a, 0); Animator_tickAt(10050); CHECK(ValueAnimator_isRunning(a)); ValueAnimator_cancel(a); CHECK(canc == 1 && en == 1 && !ValueAnimator_isRunning(a)); ValueAnimator_free(a);
  a = mk(0, 100, 100); ValueAnimator_setStartDelay(a, 50); ValueAnimator_startAt(a, 0); Animator_tickAt(40); CHECK(st == 0 && upd == 0); Animator_tickAt(100); CHECK(st == 1 && NEAR(lastv, 50, .01f)); ValueAnimator_free(a);
  a = ValueAnimator_ofInt(0, 10); ValueAnimator_setInterpolator(a, LinearInterpolator_new()); ValueAnimator_setDuration(a, 100); ValueAnimator_startAt(a, 0); Animator_tickAt(33); CHECK(ValueAnimator_getAnimatedValueInt(a) == 3); ValueAnimator_end(a); CHECK(ValueAnimator_getAnimatedValueInt(a) == 10 && !ValueAnimator_isRunning(a)); ValueAnimator_free(a);
  /* sequencial com relogio real via Looper_loopOnce */
  ValueAnimator *x = mk(0, 1, 30), *y = mk(0, 1, 30); AnimatorSet *s = AnimatorSet_new(); ValueAnimator *v[2] = { x, y }; AnimatorSet_playSequentially(s, v, 2); AnimatorSet_start(s);
  pump(25); CHECK(ValueAnimator_isRunning(x) || !ValueAnimator_isRunning(y)); pump(200); CHECK(!ValueAnimator_isRunning(x) && !ValueAnimator_isRunning(y) && en == 2); AnimatorSet_free(s); ValueAnimator_free(x); ValueAnimator_free(y);
}
static int a_st, a_en, a_rep;
static void as(Animation *a, void *u) { (void)a; (void)u; a_st++; } static void ae(Animation *a, void *u) { (void)a; (void)u; a_en++; } static void ar(Animation *a, void *u) { (void)a; (void)u; a_rep++; }
static void test_view_animation(void) {
  Animation *rot = RotateAnimation_new(0, 90, Animation_RELATIVE_TO_SELF, .5f, Animation_RELATIVE_TO_SELF, .5f); Animation_setDuration(rot, 1000); Animation_setInterpolator(rot, LinearInterpolator_new());
  Animation_start(rot, 0); Transformation t; bool more = Animation_getTransformation(rot, 500, 100, 50, &t); float x = 100, y = 25; Matrix_mapPoint(&t.matrix, &x, &y);
  CHECK(more && t.applies && NEAR(x, 85.355f, .05f) && NEAR(y, 60.355f, .05f)); x = 50; y = 25; Matrix_mapPoint(&t.matrix, &x, &y); CHECK(NEAR(x, 50, .01f) && NEAR(y, 25, .01f));
  Animation_free(rot);
  Animation *set = AnimationSet_new(true), *tr = TranslateAnimation_new(0, 100, 0, 40), *al = AlphaAnimation_new(1, 0);
  Animation_setDuration(tr, 1000); Animation_setDuration(al, 1000); Animation_setFillAfter(tr, true); Animation_setFillAfter(al, true);
  Animation_setInterpolator(tr, Interpolator_fromName("linear")); Animation_setInterpolator(al, Interpolator_fromName("linear")); Animation_addAnimation(set, tr); Animation_addAnimation(set, al);
  AnimationListener L = { as, ae, ar }; Animation_setAnimationListener(set, &L, NULL); a_st = a_en = 0;
  Animation_start(set, 0); more = Animation_getTransformation(set, 250, 10, 10, &t); x = 0; y = 0; Matrix_mapPoint(&t.matrix, &x, &y);
  CHECK(more && t.applies && NEAR(t.alpha, .75f, 1e-4f) && NEAR(x, 25, .01f) && NEAR(y, 10, .01f) && a_st == 1 && a_en == 0);
  more = Animation_getTransformation(set, 1000, 10, 10, &t); CHECK(!more && Animation_hasEnded(set) && a_en == 1 && NEAR(t.alpha, 0, 1e-4f));
  more = Animation_getTransformation(set, 1500, 10, 10, &t); CHECK(!more && t.applies && NEAR(t.alpha, 0, 1e-4f) && a_en == 1);                   /* fillAfter mantem estado final */
  Animation_free(set);
  Animation *nf = AlphaAnimation_new(0, 1); Animation_setDuration(nf, 100); Animation_start(nf, 0); Animation_getTransformation(nf, 100, 1, 1, &t); more = Animation_getTransformation(nf, 200, 1, 1, &t); CHECK(!more && !t.applies); Animation_free(nf);
  Animation *rp = AlphaAnimation_new(0, 1); Animation_setDuration(rp, 100); Animation_setRepeatCount(rp, 1); Animation_setAnimationListener(rp, &L, NULL); a_rep = 0; Animation_start(rp, 0);
  more = Animation_getTransformation(rp, 100, 1, 1, &t); CHECK(more && a_rep == 1); more = Animation_getTransformation(rp, 150, 1, 1, &t); CHECK(more && NEAR(t.alpha, .5f, 1e-4f)); more = Animation_getTransformation(rp, 200, 1, 1, &t); CHECK(!more); Animation_free(rp);
}
int main(void) {
  test_executor(); test_timer(); test_asynctask(); test_countdown(); test_sync(); test_animators(); test_view_animation();
  printf("%d verificacoes, %d falhas\n", checks, fails); return fails != 0;
}
