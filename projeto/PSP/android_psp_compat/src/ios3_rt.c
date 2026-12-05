/* ios3_rt.c - apoio do port de iOS 3 (TCB_ES1): multitoque e, no aparelho, as funcoes do sistema que so surgiram em versoes mais novas do iOS. */
#ifdef TCB_ES1
#include <string.h>
#include "android_psp.h"
#include "game_boot.h"
/* fase: 0 encostou, 1 soltou, 2 moveu; id identifica o dedo; x, y na tela logica */
void tcb_finger(int phase, const void *id, float x, float y) {
  enum { N = 5 }; static const void *ids[N]; static float fx[N], fy[N]; int s = -1, i, n = 0, idx = 0;
  for (i = 0; i < N; i++) if (ids[i] == id) s = i;
  if (s < 0) { if (phase) return; for (i = N - 1; i >= 0; i--) if (!ids[i]) s = i; if (s < 0) return; ids[s] = id; }
  fx[s] = x; fy[s] = y;
  MotionEvent me; memset(&me, 0, sizeof me); me.source = 0x1002;
  for (i = 0; i < N; i++) if (ids[i]) { if (i == s) idx = n; me.pointerId[n] = i; me.x[n] = fx[i]; me.y[n] = fy[i]; n++; }
  me.pointerCount = n; me.actionIndex = idx;
  me.action = phase == 0 ? (n == 1 ? MotionEvent_ACTION_DOWN : 5 | idx << 8) : phase == 1 ? (n == 1 ? MotionEvent_ACTION_UP : 6 | idx << 8) : MotionEvent_ACTION_MOVE;
  TCB_touch_event(&me);
  if (phase == 1) ids[s] = 0;
}

#if defined(__APPLE__) && defined(__arm__)
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
int clock_gettime(int c, struct timespec *t) { struct timeval v; (void)c; gettimeofday(&v, 0); t->tv_sec = v.tv_sec; t->tv_nsec = v.tv_usec * 1000; return 0; }   /* iOS 10 */
void _Exit(int r) { _exit(r); }
float scalbnf(float x, int n) { float m = n < 0 ? .5f : 2.f; if (n < 0) n = -n; if (n > 400) n = 400; while (n--) x *= m; return x; }
double scalbn(double x, int n) { double m = n < 0 ? .5 : 2.; if (n < 0) n = -n; if (n > 2200) n = 2200; while (n--) x *= m; return x; }
long long strtoll(const char *s, char **end, int base) {
  const char *p = s, *d; long long v = 0; int neg = 0;
  while (*p == ' ' || (*p >= 9 && *p <= 13)) p++;
  if (*p == '-' || *p == '+') neg = *p++ == '-';
  if ((base == 0 || base == 16) && *p == '0' && (p[1] | 32) == 'x') { p += 2; base = 16; } else if (!base) base = *p == '0' ? 8 : 10;
  for (d = p; ; p++) { int c = *p >= '0' && *p <= '9' ? *p - '0' : (*p | 32) >= 'a' && (*p | 32) <= 'z' ? (*p | 32) - 'a' + 10 : 99; if (c >= base) break; v = v * base + c; }
  if (end) *end = (char *)(p == d ? s : p);
  return neg ? -v : v;
}
/* Contas que o processador nao faz sozinho. O iOS 3 as tinha numa biblioteca que os SDKs atuais nao trazem. O double guarda qualquer inteiro de 32 bits,
 * entao a divisao pela unidade de ponto flutuante e exata. */
typedef unsigned u32; typedef unsigned long long u64; typedef long long s64;
u32 __udivsi3(u32 a, u32 b) { return b ? (u32)((double)a / (double)b) : 0; }
u32 __umodsi3(u32 a, u32 b) { return a - __udivsi3(a, b) * b; }
int __divsi3(int a, int b) { u32 q = __udivsi3(a < 0 ? -(u32)a : (u32)a, b < 0 ? -(u32)b : (u32)b); return (a ^ b) < 0 ? (int)-q : (int)q; }
int __modsi3(int a, int b) { return (int)((u32)a - (u32)__divsi3(a, b) * (u32)b); }
static u64 dm(u64 a, u64 b, u64 *r) {
  if (!(a >> 32) && !(b >> 32)) { u32 q = __udivsi3((u32)a, (u32)b); *r = (u32)a - q * (u32)b; return q; }
  u64 q = 0; int s;
  if (!b || b > a) { *r = a; return 0; }
  for (s = __builtin_clzll(b) - __builtin_clzll(a), b <<= s; s >= 0; s--, b >>= 1) if (a >= b) { a -= b; q |= 1ull << s; }
  *r = a; return q;
}
u64 __udivdi3(u64 a, u64 b) { u64 r; return dm(a, b, &r); }
u64 __umoddi3(u64 a, u64 b) { u64 r; dm(a, b, &r); return r; }
s64 __divdi3(s64 a, s64 b) { u64 r, q = dm(a < 0 ? -(u64)a : (u64)a, b < 0 ? -(u64)b : (u64)b, &r); return (a ^ b) < 0 ? (s64)-q : (s64)q; }
s64 __moddi3(s64 a, s64 b) { u64 r; dm(a < 0 ? -(u64)a : (u64)a, b < 0 ? -(u64)b : (u64)b, &r); return a < 0 ? (s64)-r : (s64)r; }
double __floatundidf(u64 a) { return (double)(u32)(a >> 32) * 4294967296. + (double)(u32)a; }
double __floatdidf(s64 a) { return (double)(int)(a >> 32) * 4294967296. + (double)(u32)a; }
float __floatundisf(u64 a) { return (float)__floatundidf(a); }
float __floatdisf(s64 a) { return (float)__floatdidf(a); }
u64 __fixunsdfdi(double d) { if (!(d > 0)) return 0; u32 h = (u32)(d * (1 / 4294967296.)); return (u64)h << 32 | (u32)(d - (double)h * 4294967296.); }
u64 __fixunssfdi(float f) { return __fixunsdfdi(f); }
s64 __fixdfdi(double d) { return d < 0 ? -(s64)__fixunsdfdi(-d) : (s64)__fixunsdfdi(d); }
s64 __fixsfdi(float f) { return __fixdfdi(f); }

/* Funcoes que o touchHLE nao tem (ou que param o emulador). Servem tambem no aparelho. */
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
void ap_plat_log_flush(void) { }
void _exit(int r) { exit(r); }
void __assert_rtn(const char *fn, const char *file, int line, const char *e) { fprintf(stderr, "assert: %s (%s, linha %d) em %s\n", e, file, line, fn ? fn : "?"); exit(1); }
int rmdir(const char *p) { return remove(p); }
char *strtok_r(char *s, const char *sep, char **save) {
  if (!s) s = *save;
  if (!s || !*(s += strspn(s, sep))) { *save = 0; return 0; }
  char *e = s + strcspn(s, sep); if (*e) *e++ = 0;
  *save = e; return s;
}
int inet_aton(const char *s, struct in_addr *a) { a->s_addr = inet_addr(s); return a->s_addr != INADDR_NONE || !strcmp(s, "255.255.255.255"); }
char *inet_ntoa(struct in_addr a) { static char b[20]; const unsigned char *p = (const unsigned char *)&a; snprintf(b, sizeof b, "%d.%d.%d.%d", p[0], p[1], p[2], p[3]); return b; }
/* So ha as variaveis que o proprio app define; o touchHLE escreve um aviso a cada consulta ao sistema. */
static struct { char n[24], v[700]; } g_env[4];
char *getenv(const char *n) { int i; for (i = 0; i < 4; i++) if (g_env[i].n[0] && !strcmp(g_env[i].n, n)) return g_env[i].v; return 0; }
int setenv(const char *n, const char *v, int over) {
  int i; char *o = getenv(n);
  if (o) { if (over) snprintf(o, sizeof g_env[0].v, "%s", v); return 0; }
  for (i = 0; i < 4; i++) if (!g_env[i].n[0]) { snprintf(g_env[i].n, sizeof g_env[i].n, "%s", n); snprintf(g_env[i].v, sizeof g_env[i].v, "%s", v); return 0; }
  return -1;
}
/* try/catch do Java: o longjmp do touchHLE confere a pilha e nao guarda d8-d15. Ocupa 104 dos 112 bytes do jmp_buf. */
__asm__(".text\n.align 2\n.code 32\n.globl _setjmp\n_setjmp:\n"
        "mov r12, sp\nstmia r0!, {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}\nvstmia r0, {d8-d15}\nmov r0, #0\nbx lr\n"
        ".align 2\n.globl _longjmp\n_longjmp:\n"
        "ldmia r0!, {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}\nmov sp, r12\nvldmia r0, {d8-d15}\nmovs r0, r1\nmoveq r0, #1\nbx lr\n");

/* Inicio do programa (crt1 do iOS 3.1, que os SDKs novos nao trazem): argc e argv estao na pilha. */
int NXArgc; const char **NXArgv, **environ, *__progname = "tapbattle";
extern const char _mh_execute_header;
__attribute__((used, section("__DATA,__program_vars"))) static const void *const g_vars[] = { &_mh_execute_header, &NXArgc, &NXArgv, &environ, &__progname };
__asm__(".text\n.align 2\n.code 32\n.globl start\nstart:\n"
        "ldr r0, [sp]\nadd r1, sp, #4\nadd r2, r0, #1\nadd r2, r1, r2, lsl #2\nmov r7, #0\nbic sp, sp, #7\nbl _main\nbl _exit\n");
#endif
#endif
