/* j2c v4: MainActivity_anon3 */
#include "j2c_all.h"

void MainActivity_anon3___init(MainActivity_anon3 *self) {
    if (!self) return;
}

MainActivity_anon3 *MainActivity_anon3_new(MainActivity *j2c_outer) {
    MainActivity_anon3 *self = (MainActivity_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(MainActivity_anon3));
    if (!self) return NULL;
    self->__cls = MainActivity_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    MainActivity_anon3___init(self);
    return self;
}

/* parcial: 3 TODO */
void MainActivity_anon3_onClick(MainActivity_anon3 *self, View * view) {
    J2C_TODO("metodo de objeto externo", "Intent.setClass");
    J2C_TODO("metodo inexistente", "MainActivity.startActivity");
}

