/* j2c v4: MainActivity_anon6 */
#include "j2c_all.h"

void MainActivity_anon6___init(MainActivity_anon6 *self) {
    if (!self) return;
}

MainActivity_anon6 *MainActivity_anon6_new(MainActivity *j2c_outer) {
    MainActivity_anon6 *self = (MainActivity_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(MainActivity_anon6));
    if (!self) return NULL;
    self->__cls = MainActivity_anon6_CLSID;
    self->j2c_outer = j2c_outer;
    MainActivity_anon6___init(self);
    return self;
}

/* parcial: 1 TODO */
void MainActivity_anon6_run(MainActivity_anon6 *self) {
    J2C_TODO("metodo inexistente", "MainActivity.runOnUiThread");
}

