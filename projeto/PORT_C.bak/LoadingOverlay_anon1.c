/* j2c v4: LoadingOverlay_anon1 */
#include "j2c_all.h"

void LoadingOverlay_anon1___init(LoadingOverlay_anon1 *self) {
    if (!self) return;
}

LoadingOverlay_anon1 *LoadingOverlay_anon1_new(void) {
    LoadingOverlay_anon1 *self = (LoadingOverlay_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(LoadingOverlay_anon1));
    if (!self) return NULL;
    self->__cls = LoadingOverlay_anon1_CLSID;
    LoadingOverlay_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void LoadingOverlay_anon1_run(LoadingOverlay_anon1 *self) {
    Handler_post(LoadingOverlay_UI, (Runnable)LoadingOverlay_anon1_anon1_run, LoadingOverlay_anon1_anon1_new(self));
}

