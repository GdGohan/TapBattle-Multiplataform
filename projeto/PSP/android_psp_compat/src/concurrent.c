#include "android_psp.h"
#include <stdlib.h>
#include <string.h>

static uintptr_t g_main_tid; static bool g_main_set;
static void note_main(void) { if (!g_main_set) { g_main_set = true; g_main_tid = ap_plat_thread_id(); } }
bool Thread_isMain(void) { note_main(); return ap_plat_thread_id() == g_main_tid; }   /* 1a chamada = thread principal */

/* ---------------- Thread ---------------- */
struct ApThreadObj { ApThread h; Task fn; void *user; bool started; };
Thread *Thread_new(Task fn, void *user) { note_main(); Thread *t = calloc(1, sizeof *t); if (t) { t->fn = fn; t->user = user; } return t; }
static void thr_tramp(void *p) { Thread *t = p; if (t->fn) t->fn(t->user); else Log_e("Thread", "thread sem funcao (Runnable nao traduzido); ignorada"); }
void Thread_start(Thread *t) { if (t && !t->started) { t->started = true; t->h = ap_plat_thread_start(thr_tramp, t, 0x10000); if (!t->h) Log_e("Thread", "falha ao criar thread"); } }
void Thread_join(Thread *t) { if (!t) return; if (t->h) ap_plat_thread_join(t->h); free(t); }
/* O jogo espera dialogos do Android (ExtraModes/TeamMode) num laco "Thread.sleep(10)" dentro do proprio quadro. No Android a UI roda noutra thread;
 * aqui e a mesma, entao quem dorme na thread principal precisa bombear eventos/UI/video (ap_sleep_hook, definido por cada main). */
void (*ap_sleep_hook)(void);
void Thread_sleep(int ms) { ap_plat_sleep_ms(ms); if (ap_sleep_hook && Thread_isMain()) ap_sleep_hook(); }

/* ---------------- ExecutorService ---------------- */
typedef struct Job { Task fn; void *user; struct Job *next; } Job;
struct ExecutorService { ApThread *th; int n, alive; Job *head, *tail; ApSem sem; bool shut; int active; };
static void worker(void *p) {
  ExecutorService *e = p;
  for (;;) {
    ap_plat_sem_wait(e->sem, -1);
    ap_plat_lock(); Job *j = e->head;
    if (j) { e->head = j->next; if (!e->head) e->tail = NULL; e->active++; }
    bool exit_ = !j && e->shut; ap_plat_unlock();
    if (j) { j->fn(j->user); free(j); ap_plat_lock(); e->active--; ap_plat_unlock(); }
    else if (exit_) break;
  }
  ap_plat_lock(); e->alive--; ap_plat_unlock();
}
ExecutorService *Executors_newFixedThreadPool(int n) {
  if (n < 1) n = 1; ExecutorService *e = calloc(1, sizeof *e); if (!e) return NULL;
  e->sem = ap_plat_sem_create(0); e->th = calloc((size_t)n, sizeof *e->th); if (!e->sem || !e->th) { free(e->th); free(e); return NULL; }
  e->n = n; e->alive = n; for (int i = 0; i < n; i++) e->th[i] = ap_plat_thread_start(worker, e, 0x10000);
  return e;
}
ExecutorService *Executors_newSingleThreadExecutor(void) { return Executors_newFixedThreadPool(1); }
bool ExecutorService_execute(ExecutorService *e, Task fn, void *user) {
  if (!e || !fn) return false; Job *j = malloc(sizeof *j); if (!j) return false; j->fn = fn; j->user = user; j->next = NULL;
  ap_plat_lock(); if (e->shut) { ap_plat_unlock(); free(j); return false; }
  if (e->tail) e->tail->next = j; else e->head = j; e->tail = j; ap_plat_unlock();
  ap_plat_sem_post(e->sem); return true;
}
void ExecutorService_shutdown(ExecutorService *e) {
  ap_plat_lock(); bool first = !e->shut; e->shut = true; ap_plat_unlock();
  if (first) for (int i = 0; i < e->n; i++) ap_plat_sem_post(e->sem);          /* acorda para sair apos esvaziar a fila */
}
void ExecutorService_shutdownNow(ExecutorService *e) {
  ap_plat_lock(); Job *j = e->head; e->head = e->tail = NULL; ap_plat_unlock();
  while (j) { Job *n = j->next; free(j); j = n; }
  ExecutorService_shutdown(e);
}
bool ExecutorService_isShutdown(const ExecutorService *e) { return e->shut; }
bool ExecutorService_awaitTermination(ExecutorService *e, int ms) {
  int waited = 0;
  for (;;) { ap_plat_lock(); int a = e->alive; ap_plat_unlock(); if (a == 0) return true; if (ms >= 0 && waited >= ms) return false; ap_plat_sleep_ms(2); waited += 2; }
}
void ExecutorService_free(ExecutorService *e) {
  if (!e) return; ExecutorService_shutdown(e); ExecutorService_awaitTermination(e, -1);
  for (int i = 0; i < e->n; i++) ap_plat_thread_join(e->th[i]);
  ap_plat_sem_destroy(e->sem); free(e->th); free(e);
}

/* ---------------- Timer ---------------- */
typedef struct TTask { uint32_t id; Task fn; void *user; int64_t due; int period; bool fixedRate, cancelled; struct TTask *next; } TTask;
struct Timer { ApThread th; ApSem sem; TTask *list; uint32_t nextId; bool stop, running, orphan; uintptr_t tid; };
static void timer_insert(Timer *t, TTask *k) { TTask **pp = &t->list; while (*pp && (*pp)->due <= k->due) pp = &(*pp)->next; k->next = *pp; *pp = k; }
static void timer_loop(void *p) {
  Timer *t = p; t->tid = ap_plat_thread_id();
  for (;;) {
    ap_plat_lock(); if (t->stop) { ap_plat_unlock(); break; }
    TTask *k = t->list; int64_t now = ap_plat_ticks_ms(); int wait = -1;
    if (k && k->cancelled) { t->list = k->next; ap_plat_unlock(); free(k); continue; }
    if (k) { if (k->due <= now) { t->list = k->next; wait = 0; } else wait = (int)(k->due - now); }
    ap_plat_unlock();
    if (wait < 0 || wait > 0) { ap_plat_sem_wait(t->sem, wait); continue; }       /* acorda por post (nova tarefa/cancel) ou prazo */
    k->fn(k->user);
    ap_plat_lock();
    if (k->period > 0 && !k->cancelled && !t->stop) { k->due = k->fixedRate ? k->due + k->period : ap_plat_ticks_ms() + k->period; timer_insert(t, k); ap_plat_unlock(); }
    else { ap_plat_unlock(); free(k); }
  }
  ap_plat_lock(); t->running = false; bool orphan = t->orphan; ap_plat_unlock();
  if (orphan) {                                        /* cancel() chamado de dentro de uma tarefa: limpa aqui */
    while (t->list) { TTask *n = t->list->next; free(t->list); t->list = n; }
    ap_plat_sem_destroy(t->sem); free(t);
  }
}
Timer *Timer_new(void) {
  Timer *t = calloc(1, sizeof *t); if (!t) return NULL; t->sem = ap_plat_sem_create(0); t->running = true;
  t->th = ap_plat_thread_start(timer_loop, t, 0x10000); return t;
}
static TimerTask tsched(Timer *t, Task fn, void *user, int delay, int period, bool fixedRate) {
  TimerTask h = { t, 0 }; if (!t || !fn) return h; TTask *k = calloc(1, sizeof *k); if (!k) return h;
  k->fn = fn; k->user = user; k->period = period; k->fixedRate = fixedRate; k->due = ap_plat_ticks_ms() + (delay > 0 ? delay : 0);
  ap_plat_lock(); if (t->stop) { ap_plat_unlock(); free(k); return h; }
  k->id = ++t->nextId; h.id = k->id; timer_insert(t, k); ap_plat_unlock(); ap_plat_sem_post(t->sem); return h;
}
TimerTask Timer_schedule(Timer *t, Task fn, void *u, int d) { return tsched(t, fn, u, d, 0, false); }
TimerTask Timer_schedulePeriodic(Timer *t, Task fn, void *u, int d, int p) { return tsched(t, fn, u, d, p, false); }
TimerTask Timer_scheduleAtFixedRate(Timer *t, Task fn, void *u, int d, int p) { return tsched(t, fn, u, d, p, true); }
bool TimerTask_cancel(TimerTask h) {
  if (!h.timer || !h.id) return false; bool found = false; ap_plat_lock();
  for (TTask *k = h.timer->list; k; k = k->next) if (k->id == h.id && !k->cancelled) { k->cancelled = true; found = true; }
  ap_plat_unlock(); if (found) ap_plat_sem_post(h.timer->sem);
  /* tarefa em execucao no momento: o laco nao a reagenda se ela nao estiver na lista -> cancelamento perdido; trate-o pelo 'user' se precisar */
  return found;
}
void Timer_cancel(Timer *t) {
  if (!t) return; ap_plat_lock(); t->stop = true; bool self = t->tid == ap_plat_thread_id(); if (self) t->orphan = true; ap_plat_unlock();
  ap_plat_sem_post(t->sem);
  if (self) return;                                  /* a propria thread do Timer termina e se libera */
  ap_plat_thread_join(t->th);
  while (t->list) { TTask *n = t->list->next; free(t->list); t->list = n; }
  ap_plat_sem_destroy(t->sem); free(t);
}

/* ---------------- AsyncTask ---------------- */
struct AsyncTask { AsyncTaskCallbacks cb; void *user, *params, *result; volatile int cancelled, finished; };
static ExecutorService *g_serial, *g_pool; static Handler *g_ui;
static Handler *ui(void) { if (!g_ui) g_ui = Handler_new(Looper_getMainLooper()); return g_ui; }
static void at_post(void *p) {
  AsyncTask *t = p;
  if (t->cancelled) { if (t->cb.onCancelled) t->cb.onCancelled(t, t->result, t->user); }
  else if (t->cb.onPostExecute) t->cb.onPostExecute(t, t->result, t->user);
  free(t);
}
static void at_run(void *p) {
  AsyncTask *t = p; t->result = t->cb.doInBackground ? t->cb.doInBackground(t, t->params, t->user) : NULL;
  t->finished = 1; Handler_post(ui(), at_post, t);
}
static void at_pre(void *p) {                                           /* main: onPreExecute e depois enfileira o trabalho */
  AsyncTask *t = p; if (t->cb.onPreExecute) t->cb.onPreExecute(t, t->user);
  ExecutorService *e = (t->finished == -1) ? g_pool : g_serial; t->finished = 0;
  if (!ExecutorService_execute(e, at_run, t)) { t->cancelled = 1; Handler_post(ui(), at_post, t); }
}
AsyncTask *AsyncTask_new(const AsyncTaskCallbacks *cb, void *user) { AsyncTask *t = calloc(1, sizeof *t); if (t) { t->cb = *cb; t->user = user; } return t; }
static void at_exec(AsyncTask *t, void *params, bool pool) {
  if (!g_serial) g_serial = Executors_newSingleThreadExecutor(); if (pool && !g_pool) g_pool = Executors_newFixedThreadPool(4);
  t->params = params; t->finished = pool ? -1 : 0;
  if (Thread_isMain()) at_pre(t); else Handler_post(ui(), at_pre, t);        /* onPreExecute so na thread principal */
}
void AsyncTask_execute(AsyncTask *t, void *p) { at_exec(t, p, false); }
void AsyncTask_executeOnPool(AsyncTask *t, void *p) { at_exec(t, p, true); }
typedef struct { AsyncTask *t; void *v; } Prog;
static void at_prog(void *p) { Prog *g = p; if (g->t->cb.onProgressUpdate && !g->t->cancelled) g->t->cb.onProgressUpdate(g->t, g->v, g->t->user); free(g); }
void AsyncTask_publishProgress(AsyncTask *t, void *v) {
  if (t->cancelled) return; Prog *g = malloc(sizeof *g); if (!g) return; g->t = t; g->v = v; Handler_post(ui(), at_prog, g);
}
bool AsyncTask_cancel(AsyncTask *t, bool mayInterrupt) { (void)mayInterrupt; if (t->cancelled) return false; t->cancelled = 1; return true; }
bool AsyncTask_isCancelled(AsyncTask *t) { return t->cancelled != 0; }

/* ---------------- CountDownTimer ---------------- */
struct CountDownTimer { int64_t total, tick, stop; void (*onTick)(int64_t, void *); void (*onFinish)(void *); void *user; Handler *h; bool cancelled, running; };
static void cdt_step(void *p) {
  CountDownTimer *c = p; if (c->cancelled) return;
  int64_t left = c->stop - ap_plat_ticks_ms();
  if (left <= 0) { c->running = false; if (c->onFinish) c->onFinish(c->user); return; }
  int64_t ts = ap_plat_ticks_ms(); if (c->onTick) c->onTick(left, c->user); if (c->cancelled) return;
  int64_t dur = ap_plat_ticks_ms() - ts, delay;
  if (left < c->tick) { delay = left - dur; if (delay < 0) delay = 0; }
  else { delay = c->tick - dur; while (delay < 0) delay += c->tick; }
  Handler_postDelayed(c->h, cdt_step, c, delay);
}
CountDownTimer *CountDownTimer_new(int64_t total, int64_t tick, void (*onTick)(int64_t, void *), void (*onFinish)(void *), void *user) {
  CountDownTimer *c = calloc(1, sizeof *c); if (!c) return NULL;
  c->total = total; c->tick = tick > 0 ? tick : 1; c->onTick = onTick; c->onFinish = onFinish; c->user = user; c->h = Handler_new(Looper_getMainLooper()); return c;
}
void CountDownTimer_start(CountDownTimer *c) {
  Handler_removeCallbacksAndMessages(c->h, NULL); c->cancelled = false; c->running = true;
  if (c->total <= 0) { c->running = false; if (c->onFinish) c->onFinish(c->user); return; }
  c->stop = ap_plat_ticks_ms() + c->total; Handler_post(c->h, cdt_step, c);
}
void CountDownTimer_cancel(CountDownTimer *c) { c->cancelled = true; c->running = false; Handler_removeCallbacksAndMessages(c->h, NULL); }
void CountDownTimer_free(CountDownTimer *c) { if (!c) return; Handler_free(c->h); free(c); }

/* ---------------- Latch / Lock / Atomic ---------------- */
struct CountDownLatch { int count; };
CountDownLatch *CountDownLatch_new(int n) { CountDownLatch *l = calloc(1, sizeof *l); if (l) l->count = n; return l; }
void CountDownLatch_countDown(CountDownLatch *l) { ap_plat_lock(); if (l->count > 0) l->count--; ap_plat_unlock(); }
int CountDownLatch_getCount(CountDownLatch *l) { ap_plat_lock(); int c = l->count; ap_plat_unlock(); return c; }
bool CountDownLatch_await(CountDownLatch *l, int ms) {
  int w = 0; while (CountDownLatch_getCount(l) > 0) { if (ms >= 0 && w >= ms) return false; ap_plat_sleep_ms(1); w++; } return true;
}
void CountDownLatch_free(CountDownLatch *l) { free(l); }

struct ReentrantLock { ApSem sem; uintptr_t owner; int depth; };
ReentrantLock *ReentrantLock_new(void) { ReentrantLock *l = calloc(1, sizeof *l); if (l) l->sem = ap_plat_sem_create(1); return l; }
bool ReentrantLock_tryLock(ReentrantLock *l) {
  uintptr_t me = ap_plat_thread_id(); ap_plat_lock();
  if (l->depth > 0 && l->owner == me) { l->depth++; ap_plat_unlock(); return true; }
  ap_plat_unlock(); if (!ap_plat_sem_wait(l->sem, 0)) return false;
  ap_plat_lock(); l->owner = me; l->depth = 1; ap_plat_unlock(); return true;
}
void ReentrantLock_lock(ReentrantLock *l) {
  uintptr_t me = ap_plat_thread_id(); ap_plat_lock();
  if (l->depth > 0 && l->owner == me) { l->depth++; ap_plat_unlock(); return; }
  ap_plat_unlock(); ap_plat_sem_wait(l->sem, -1); ap_plat_lock(); l->owner = me; l->depth = 1; ap_plat_unlock();
}
void ReentrantLock_unlock(ReentrantLock *l) {
  ap_plat_lock(); if (l->depth > 0 && --l->depth == 0) { l->owner = 0; ap_plat_unlock(); ap_plat_sem_post(l->sem); return; } ap_plat_unlock();
}
void ReentrantLock_free(ReentrantLock *l) { if (l) { ap_plat_sem_destroy(l->sem); free(l); } }

bool AtomicBoolean_get(AtomicBoolean *a) { ap_plat_lock(); int v = a->v; ap_plat_unlock(); return v != 0; }
void AtomicBoolean_set(AtomicBoolean *a, bool v) { ap_plat_lock(); a->v = v; ap_plat_unlock(); }
bool AtomicBoolean_getAndSet(AtomicBoolean *a, bool v) { ap_plat_lock(); int o = a->v; a->v = v; ap_plat_unlock(); return o != 0; }
bool AtomicBoolean_compareAndSet(AtomicBoolean *a, bool e, bool u) { ap_plat_lock(); bool ok = (a->v != 0) == e; if (ok) a->v = u; ap_plat_unlock(); return ok; }
int AtomicInteger_get(AtomicInteger *a) { ap_plat_lock(); int v = a->v; ap_plat_unlock(); return v; }
void AtomicInteger_set(AtomicInteger *a, int v) { ap_plat_lock(); a->v = v; ap_plat_unlock(); }
int AtomicInteger_addAndGet(AtomicInteger *a, int d) { ap_plat_lock(); int v = (a->v += d); ap_plat_unlock(); return v; }
int AtomicInteger_incrementAndGet(AtomicInteger *a) { return AtomicInteger_addAndGet(a, 1); }
bool AtomicReferenceArray_init(AtomicReferenceArray *a, int n) { a->slot = calloc((size_t)n, sizeof(void *)); a->n = a->slot ? n : 0; return a->slot != NULL; }
void *AtomicReferenceArray_get(AtomicReferenceArray *a, int i) { if (i < 0 || i >= a->n) return NULL; ap_plat_lock(); void *v = a->slot[i]; ap_plat_unlock(); return v; }
void AtomicReferenceArray_set(AtomicReferenceArray *a, int i, void *v) { if (i < 0 || i >= a->n) return; ap_plat_lock(); a->slot[i] = v; ap_plat_unlock(); }
void AtomicReferenceArray_free(AtomicReferenceArray *a) { free(a->slot); a->slot = NULL; a->n = 0; }
