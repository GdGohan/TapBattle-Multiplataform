/* j2c v4: LoadingOverlay_anon3 */
#include "j2c_all.h"

void LoadingOverlay_anon3___init(LoadingOverlay_anon3 *self) {
    if (!self) return;
}

LoadingOverlay_anon3 *LoadingOverlay_anon3_new(void) {
    LoadingOverlay_anon3 *self = (LoadingOverlay_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(LoadingOverlay_anon3));
    if (!self) return NULL;
    self->__cls = LoadingOverlay_anon3_CLSID;
    LoadingOverlay_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void LoadingOverlay_anon3_run(LoadingOverlay_anon3 *self) {
    if ((LoadingOverlay_inst != NULL)) {
        LoadingOverlay_set(LoadingOverlay_inst, NULL);
    }
    (LoadingOverlay_inst = NULL);
}

