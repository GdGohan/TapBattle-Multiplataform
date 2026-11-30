/* j2c v4: ForegroundService_anon1 */
#include "j2c_all.h"

void ForegroundService_anon1___init(ForegroundService_anon1 *self) {
    if (!self) return;
}

ForegroundService_anon1 *ForegroundService_anon1_new(ForegroundService *j2c_outer) {
    ForegroundService_anon1 *self = (ForegroundService_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ForegroundService_anon1));
    if (!self) return NULL;
    self->__cls = ForegroundService_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    ForegroundService_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void ForegroundService_anon1_run(ForegroundService_anon1 *self) {
    while (self->j2c_outer->rodando) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        Thread_sleep(5000);
        }
    }
}

