/* j2c v4: Perf (de Perf.java) */
#ifndef J2C_PERF_H
#define J2C_PERF_H

typedef struct Perf {
    int32_t __cls;
} Perf;

extern int32_t Perf_SETACT;
extern int32_t Perf_XML;
extern int32_t Perf_SOUNDLOAD;
extern int32_t Perf_PLAYSE;
extern int32_t Perf_ACTREQ;
extern const char * * Perf_NAMES;
extern int64_t * Perf_acc;
extern int32_t * Perf_cnt;
extern bool Perf_enabled;
extern int64_t Perf_lastRun;
extern int32_t Perf_frames;
extern int32_t Perf_logged;

void Perf___init(Perf *self);
Perf *Perf_new(void);
bool Perf_on(void);
const char * Perf_where(int32_t md);
int64_t Perf_t(void);
void Perf_add(int32_t tag, int64_t t0);
void Perf_frame(void);
void Perf__clinit(void);
#endif
