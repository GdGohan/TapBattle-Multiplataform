/* j2c v4: AndroidData_anon1 */
#include "j2c_all.h"

void AndroidData_anon1___init(AndroidData_anon1 *self) {
    if (!self) return;
}

AndroidData_anon1 *AndroidData_anon1_new(AndroidData *j2c_outer) {
    AndroidData_anon1 *self = (AndroidData_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(AndroidData_anon1));
    if (!self) return NULL;
    self->__cls = AndroidData_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    AndroidData_anon1___init(self);
    return self;
}

/* parcial: 2 TODO */
void AndroidData_anon1_run(AndroidData_anon1 *self) {
    AndroidData_moverPastaSAF(self->j2c_outer, self->j2c_outer->uriPermitida, ((!AndroidData_Android14) ? J2C_TODO("metodo desconhecido", "getCacheDir") : J2C_TODO("metodo desconhecido", "getExternalFilesDir")));
    (AndroidData_sucesso = true);
    Handler_post(Handler_new(Looper_getMainLooper()), (Runnable)AndroidData_anon1_anon1_run, AndroidData_anon1_anon1_new(self));
}

