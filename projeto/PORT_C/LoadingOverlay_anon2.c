/* j2c v4: LoadingOverlay_anon2 */
#include "j2c_all.h"

void LoadingOverlay_anon2___init(LoadingOverlay_anon2 *self) {
    if (!self) return;
}

LoadingOverlay_anon2 *LoadingOverlay_anon2_new(void) {
    LoadingOverlay_anon2 *self = (LoadingOverlay_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(LoadingOverlay_anon2));
    if (!self) return NULL;
    self->__cls = LoadingOverlay_anon2_CLSID;
    LoadingOverlay_anon2___init(self);
    return self;
}

/* parcial: 2 TODO */
void LoadingOverlay_anon2_run(LoadingOverlay_anon2 *self) {
    if ((LoadingOverlay_inst != NULL)) {
        {
        J2C_TODO("metodo inexistente", "LoadingOverlay.setVisibility");
        LoadingOverlay_set(LoadingOverlay_inst, NULL);
        }
    }
}

