/* j2c v4: smap_anon1 */
#include "j2c_all.h"

void smap_anon1___init(smap_anon1 *self) {
    if (!self) return;
}

smap_anon1 *smap_anon1_new(smap *j2c_outer) {
    smap_anon1 *self = (smap_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(smap_anon1));
    if (!self) return NULL;
    self->__cls = smap_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    smap_anon1___init(self);
    return self;
}

/* parcial: 2 TODO */
void smap_anon1_onClick(smap_anon1 *self, View * view) {
    J2C_TODO("metodo desconhecido", "startActivity");
}

