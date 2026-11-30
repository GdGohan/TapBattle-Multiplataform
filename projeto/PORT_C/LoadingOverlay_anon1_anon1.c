/* j2c v4: LoadingOverlay_anon1_anon1 */
#include "j2c_all.h"

void LoadingOverlay_anon1_anon1___init(LoadingOverlay_anon1_anon1 *self) {
    if (!self) return;
}

LoadingOverlay_anon1_anon1 *LoadingOverlay_anon1_anon1_new(LoadingOverlay_anon1 *j2c_outer) {
    LoadingOverlay_anon1_anon1 *self = (LoadingOverlay_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(LoadingOverlay_anon1_anon1));
    if (!self) return NULL;
    self->__cls = LoadingOverlay_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    LoadingOverlay_anon1_anon1___init(self);
    return self;
}

/* parcial: 20 TODO */
void LoadingOverlay_anon1_anon1_run(LoadingOverlay_anon1_anon1 *self) {
    if ((!J2C_TODO("campo desconhecido", "wanted"))) {
        return;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    Context * c = Utility_activ;
    if ((!J2C_isinst((const void *)(c), (int32_t)(0)))) {
        return;
    }
    Activity * act = ((Activity *)(c));
    if ((J2C_TODO("campo desconhecido", "inst") == NULL)) {
        {
        LayoutParams * params = J2C_TODO("new de classe externa", "LayoutParams");
        (J2C_TODO("campo de objeto externo", "LayoutParams.gravity") = Gravity_CENTER);
        (J2C_TODO("campo desconhecido", "inst") = LoadingOverlay_new(act));
        J2C_TODO("metodo de objeto externo", "Activity.addContentView");
        }
    }
    Data * nd = J2C_TODO("campo desconhecido", "pending");
    (J2C_TODO("campo desconhecido", "pending") = NULL);
    if ((nd != NULL)) {
        J2C_TODO("metodo de objeto sem tipo", "set");
    }
    J2C_TODO("metodo de objeto sem tipo", "setVisibility");
    J2C_TODO("metodo de objeto sem tipo", "invalidate");
}

