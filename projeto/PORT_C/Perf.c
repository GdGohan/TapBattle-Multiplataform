/* j2c v4: Perf */
#include "j2c_all.h"

int32_t Perf_SETACT;
int32_t Perf_XML;
int32_t Perf_SOUNDLOAD;
int32_t Perf_PLAYSE;
int32_t Perf_ACTREQ;
const char * * Perf_NAMES;
int64_t * Perf_acc;
int32_t * Perf_cnt;
bool Perf_enabled;
int64_t Perf_lastRun;
int32_t Perf_frames;
int32_t Perf_logged;
void Perf___init(Perf *self) {
    if (!self) return;
}

Perf *Perf_new(void) {
    Perf *self = (Perf *)J2C_OBJECT_CALLOC(1, sizeof(Perf));
    if (!self) return NULL;
    self->__cls = Perf_CLSID;
    Perf___init(self);
    return self;
}

/* completo: 0 TODO */
bool Perf_on(void) {
    return Perf_enabled;
}

/* parcial: 2 TODO */
const char * Perf_where(int32_t md) {
    StackTraceElement * * st = ((StackTraceElement **)J2C_ex_stackTrace(J2C_ex_new(J2C_EX_Throwable, (const char *)(NULL))));
    for (int32_t i = 0; (i < J2C_ALEN(st)); (i++)) {
        {
        const char * m = J2C_TODO("metodo de objeto externo", "StackTraceElement.getMethodName");
        if (((!Str_startsWith(m, "_SetAct")) && (!Str_eq(m, "where")))) {
            {
            return J2C_concat(J2C_concat(J2C_concat(J2C_concat(m, ":"), Str_valueOfI((int32_t)(J2C_TODO("metodo de objeto externo", "StackTraceElement.getLineNumber")))), " md="), Str_valueOfI((int32_t)(md)));
            }
        }
        }
    }
    return "?";
}

/* completo: 0 TODO */
int64_t Perf_t(void) {
    return (Perf_enabled ? J2C_nanos() : 0LL);
}

/* completo: 0 TODO */
void Perf_add(int32_t tag, int64_t t0) {
    if ((t0 == 0LL)) {
        return;
    }
    (Perf_acc[tag] += ((intptr_t)(J2C_nanos()) - (intptr_t)(t0)));
    (Perf_cnt[tag]++);
}

/* completo: 0 TODO */
void Perf_frame(void) {
    if ((((Perf_frames++) % 120) == 0)) {
        (Perf_enabled = Utility_DebugProfile());
    }
    if ((!Perf_enabled)) {
        return;
    }
    if ((((Perf_frames % 60) == 0) && (Perf_logged < 150))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        LogUtil_logDebug(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("Perf: objsVivos=", Str_valueOfI((int32_t)(TCBManajer_liveObjects(GlobalWork_getTCBM(Utility_GetGlobalWork()))))), " char="), Str_valueOfI((int32_t)(TCBManajer_LoadData[3]))), "/"), Str_valueOfI((int32_t)(TCBManajer_LoadData[4]))), "logDebug");
        (Perf_logged++);
        }
    }
    int64_t now = J2C_nanos();
    if ((Perf_lastRun != 0LL)) {
        {
        int64_t ms = ((now - Perf_lastRun) / 1000000LL);
        if (((ms > 50) && (Perf_logged < 150))) {
            {
            J2CSB * sb = J2CSB_append(J2CSB_appendI(J2CSB_append(J2CSB_new(), "Perf: quadro="), ms), "ms");
            for (int32_t i = 0; (i < J2C_ALEN(Perf_NAMES)); (i++)) {
                {
                J2CSB_appendI(J2CSB_append(J2CSB_appendI(J2CSB_appendC(J2CSB_append(J2CSB_appendC(sb, ' '), Perf_NAMES[i]), '='), (Perf_acc[i] / 1000000LL)), "ms/"), Perf_cnt[i]);
                }
            }
            J2CSB_appendI(J2CSB_appendC(J2CSB_appendI(J2CSB_append(sb, " char="), TCBManajer_LoadData[3]), '/'), TCBManajer_LoadData[4]);
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            J2CSB_appendI(J2CSB_append(sb, " objsVivos="), TCBManajer_liveObjects(GlobalWork_getTCBM(Utility_GetGlobalWork())));
            LogUtil_logDebug(J2CSB_str(sb), "logDebug");
            (Perf_logged++);
            }
        }
        }
    }
    for (int32_t i = 0; (i < J2C_ALEN(Perf_acc)); (i++)) {
        {
        (Perf_acc[i] = 0LL);
        (Perf_cnt[i] = 0);
        }
    }
    (Perf_lastRun = now);
}

void Perf__clinit(void) {
    Perf_SETACT = 0;
    Perf_XML = 1;
    Perf_SOUNDLOAD = 2;
    Perf_PLAYSE = 3;
    Perf_ACTREQ = 4;
    Perf_NAMES = J2C_ARRLIT(const char *, 5, "setAct", "xml", "soundLoad", "playSE", "actReq");
    Perf_acc = J2C_NEWARR(int64_t, J2C_ALEN(Perf_NAMES));
    Perf_cnt = J2C_NEWARR(int32_t, J2C_ALEN(Perf_NAMES));
}

