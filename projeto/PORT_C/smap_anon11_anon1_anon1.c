/* j2c v4: smap_anon11_anon1_anon1 */
#include "j2c_all.h"

void smap_anon11_anon1_anon1___init(smap_anon11_anon1_anon1 *self) {
    if (!self) return;
}

smap_anon11_anon1_anon1 *smap_anon11_anon1_anon1_new(smap_anon11_anon1 *j2c_outer) {
    smap_anon11_anon1_anon1 *self = (smap_anon11_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(smap_anon11_anon1_anon1));
    if (!self) return NULL;
    self->__cls = smap_anon11_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    smap_anon11_anon1_anon1___init(self);
    return self;
}

/* parcial: 4 TODO */
void smap_anon11_anon1_anon1_run(smap_anon11_anon1_anon1 *self) {
    J2C_TODO("metodo de objeto sem tipo", "setProgress");
}

