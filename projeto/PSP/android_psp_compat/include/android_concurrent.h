#ifndef ANDROID_CONCURRENT_H
#define ANDROID_CONCURRENT_H
/* Concorrencia usada pelo java: Thread, Executors/ExecutorService, ScheduledExecutorService, Timer/TimerTask,
 * AsyncTask, CountDownTimer, CountDownLatch, ReentrantLock, Atomic*.
 * Threads de usuario do PSP (sceKernelCreateThread); semaforos do kernel. Callbacks de UI
 * (onPostExecute, onTick...) sempre rodam na thread principal via Looper_loopOnce(). */

typedef void (*Task)(void *user);                    /* Runnable / TimerTask.run */

/* ---------------- Thread ---------------- */
typedef struct ApThreadObj Thread;
Thread *Thread_new(Task fn, void *user);             /* new Thread(runnable) */
void    Thread_start(Thread *t);
void    Thread_join(Thread *t);                      /* join() e libera o objeto */
void    Thread_sleep(int ms);                        /* Thread.sleep */
bool    Thread_isMain(void);

/* ---------------- ExecutorService (Executors.newFixedThreadPool / newSingleThreadExecutor) ---------------- */
typedef struct ExecutorService ExecutorService;
ExecutorService *Executors_newFixedThreadPool(int n);
ExecutorService *Executors_newSingleThreadExecutor(void);
bool  ExecutorService_execute(ExecutorService *e, Task fn, void *user);   /* false se ja foi shutdown */
void  ExecutorService_shutdown(ExecutorService *e);        /* termina as tarefas pendentes e para */
void  ExecutorService_shutdownNow(ExecutorService *e);     /* descarta as pendentes */
bool  ExecutorService_isShutdown(const ExecutorService *e);
bool  ExecutorService_awaitTermination(ExecutorService *e, int timeoutMs);
void  ExecutorService_free(ExecutorService *e);            /* shutdown + await + libera */

/* ---------------- Timer / TimerTask / ScheduledExecutorService ---------------- */
typedef struct Timer Timer;                                 /* uma thread; tarefas rodam em serie */
typedef struct { Timer *timer; uint32_t id; } TimerTask;    /* alca por valor (seguro apos termino) */
Timer    *Timer_new(void);
TimerTask Timer_schedule(Timer *t, Task fn, void *user, int delayMs);
TimerTask Timer_schedulePeriodic(Timer *t, Task fn, void *user, int delayMs, int periodMs);   /* fixed-delay */
TimerTask Timer_scheduleAtFixedRate(Timer *t, Task fn, void *user, int delayMs, int periodMs);
bool      TimerTask_cancel(TimerTask task);
void      Timer_cancel(Timer *t);                           /* cancela tudo, para a thread e libera */
typedef Timer ScheduledExecutorService;
#define Executors_newSingleThreadScheduledExecutor Timer_new
#define ScheduledExecutorService_schedule(e,fn,u,d)                       Timer_schedule(e,fn,u,d)
#define ScheduledExecutorService_scheduleAtFixedRate(e,fn,u,d,p)          Timer_scheduleAtFixedRate(e,fn,u,d,p)
#define ScheduledExecutorService_scheduleWithFixedDelay(e,fn,u,d,p)       Timer_schedulePeriodic(e,fn,u,d,p)
#define ScheduledExecutorService_shutdown(e)                              Timer_cancel(e)

/* ---------------- AsyncTask ----------------
 * Objeto alocado por AsyncTask_new e LIBERADO AUTOMATICAMENTE depois de onPostExecute/onCancelled.
 * Nao o use depois que esses callbacks rodarem. */
typedef struct AsyncTask AsyncTask;
typedef struct {
  void (*onPreExecute)(AsyncTask *t, void *user);                           /* main */
  void *(*doInBackground)(AsyncTask *t, void *params, void *user);          /* thread de fundo */
  void (*onProgressUpdate)(AsyncTask *t, void *progress, void *user);       /* main */
  void (*onPostExecute)(AsyncTask *t, void *result, void *user);            /* main */
  void (*onCancelled)(AsyncTask *t, void *result, void *user);              /* main */
} AsyncTaskCallbacks;
AsyncTask *AsyncTask_new(const AsyncTaskCallbacks *cb, void *user);
void  AsyncTask_execute(AsyncTask *t, void *params);          /* fila serial (como AsyncTask.execute) */
void  AsyncTask_executeOnPool(AsyncTask *t, void *params);    /* THREAD_POOL_EXECUTOR (4 threads) */
void  AsyncTask_publishProgress(AsyncTask *t, void *progress);/* chamar do doInBackground; 'progress' deve viver ate o callback */
bool  AsyncTask_cancel(AsyncTask *t, bool mayInterrupt);
bool  AsyncTask_isCancelled(AsyncTask *t);

/* ---------------- CountDownTimer (na thread principal) ---------------- */
typedef struct CountDownTimer CountDownTimer;
CountDownTimer *CountDownTimer_new(int64_t totalMs, int64_t tickMs, void (*onTick)(int64_t msLeft, void *u), void (*onFinish)(void *u), void *user);
void CountDownTimer_start(CountDownTimer *c);
void CountDownTimer_cancel(CountDownTimer *c);
void CountDownTimer_free(CountDownTimer *c);

/* ---------------- CountDownLatch / ReentrantLock / Atomic* ---------------- */
typedef struct CountDownLatch CountDownLatch;
CountDownLatch *CountDownLatch_new(int count);
void  CountDownLatch_countDown(CountDownLatch *l);
bool  CountDownLatch_await(CountDownLatch *l, int timeoutMs);   /* timeout<0: espera sempre */
int   CountDownLatch_getCount(CountDownLatch *l);
void  CountDownLatch_free(CountDownLatch *l);

typedef struct ReentrantLock ReentrantLock;
ReentrantLock *ReentrantLock_new(void);
void  ReentrantLock_lock(ReentrantLock *l);
bool  ReentrantLock_tryLock(ReentrantLock *l);
void  ReentrantLock_unlock(ReentrantLock *l);
void  ReentrantLock_free(ReentrantLock *l);

typedef struct { volatile int v; } AtomicBoolean;               /* usa o mutex global (o Allegrex nao tem LL/SC) */
typedef struct { volatile int v; } AtomicInteger;
bool AtomicBoolean_get(AtomicBoolean *a);
void AtomicBoolean_set(AtomicBoolean *a, bool v);
bool AtomicBoolean_compareAndSet(AtomicBoolean *a, bool expect, bool update);
bool AtomicBoolean_getAndSet(AtomicBoolean *a, bool v);
int  AtomicInteger_get(AtomicInteger *a);
void AtomicInteger_set(AtomicInteger *a, int v);
int  AtomicInteger_incrementAndGet(AtomicInteger *a);
int  AtomicInteger_addAndGet(AtomicInteger *a, int d);
typedef struct { void **slot; int n; } AtomicReferenceArray;     /* AtomicReferenceArray<String> do Palette.slot */
bool  AtomicReferenceArray_init(AtomicReferenceArray *a, int n);
void *AtomicReferenceArray_get(AtomicReferenceArray *a, int i);
void  AtomicReferenceArray_set(AtomicReferenceArray *a, int i, void *v);
void  AtomicReferenceArray_free(AtomicReferenceArray *a);
#endif
