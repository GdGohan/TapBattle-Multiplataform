/* j2c v4: CharStore_anon5 */
#include "j2c_all.h"

void CharStore_anon5___init(CharStore_anon5 *self) {
    if (!self) return;
}

CharStore_anon5 *CharStore_anon5_new(CharStore *j2c_outer) {
    CharStore_anon5 *self = (CharStore_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(CharStore_anon5));
    if (!self) return NULL;
    self->__cls = CharStore_anon5_CLSID;
    self->j2c_outer = j2c_outer;
    CharStore_anon5___init(self);
    return self;
}

/* parcial: 2 TODO */
void CharStore_anon5_onClick(CharStore_anon5 *self, View * v) {
    Intent * i = J2C_TODO("new de classe externa", "Intent");
    J2C_TODO("metodo desconhecido", "startActivity");
}

