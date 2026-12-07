/* ap_prof.h — profiler leve (PC e PSP). Mede tempo por fase, alocacoes/liberacoes por quadro e memoria.
 * Uso: PROF_BEGIN(PROF_RUN); ...; PROF_END(PROF_RUN);  e ap_prof_frame() uma vez por quadro.
 * Saida: uma linha a cada AP_PROF_PERIOD quadros no log (ms0:/PSP/GAME/TCB/log.txt no PSP, stderr no PC).
 * Desligue com -DAP_PROF_OFF (as macros viram no-ops). */
#ifndef AP_PROF_H
#define AP_PROF_H
#include <stdint.h>
enum { PROF_INPUT, PROF_LOOPER, PROF_ANIM, PROF_RUN, PROF_DRAW_OTHER, PROF_ONDRAW, PROF_GLEND, PROF_MODEL, PROF_GPU, PROF_TEX, PROF_DRAWFN, PROF_DRAWEXEC, PROF_G2D, PROF_OSB, PROF_SORT, PROF_NMBACK, PROF_NMINL, PROF_NMDRAW, PROF_SPR, PROF_NEWS, PROF_WB, PROF_WEATHER, PROF_SHADOW, PROF_N };
#ifndef AP_PROF_OFF
extern uint64_t ap_prof_t0[PROF_N], ap_prof_acc[PROF_N], ap_prof_max[PROF_N];
uint64_t ap_prof_now_us(void);
extern int ap_prof_ntex;                 /* texturas criadas no periodo */
void ap_prof_frame(void);                 /* fim de quadro: acumula e, a cada periodo, imprime */
void ap_prof_note_state(const char *s);   /* texto curto com os estados (md) das tarefas, para o relatorio */
void ap_prof_scan_tasks(void);
void ap_prof_md(int md, uint64_t us);     /* acumula o tempo gasto no estado md (top-3 sai no relatorio) */
#define PROF_BEGIN(i) (ap_prof_t0[i] = ap_prof_now_us())
#define PROF_END(i) do { uint64_t d_ = ap_prof_now_us() - ap_prof_t0[i]; ap_prof_acc[i] += d_; if (d_ > ap_prof_max[i]) ap_prof_max[i] = d_; } while (0)
#else
static inline uint64_t ap_prof_now_us(void) { return 0; }
static inline void ap_prof_md(int md, uint64_t us) { (void)md; (void)us; }
static int ap_prof_ntex;                  /* gles_core.c conta texturas; sem profiler e so um contador local */
#define PROF_BEGIN(i) ((void)0)
#define PROF_END(i) ((void)0)
static inline void ap_prof_frame(void) {}
static inline void ap_prof_scan_tasks(void) {}
static inline void ap_prof_note_state(const char *s) { (void)s; }
#endif
#endif
