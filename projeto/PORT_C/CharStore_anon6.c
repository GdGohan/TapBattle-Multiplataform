/* j2c v4: CharStore_anon6 */
#include "j2c_all.h"

void CharStore_anon6___init(CharStore_anon6 *self) {
    if (!self) return;
}

CharStore_anon6 *CharStore_anon6_new(CharStore *j2c_outer) {
    CharStore_anon6 *self = (CharStore_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(CharStore_anon6));
    if (!self) return NULL;
    self->__cls = CharStore_anon6_CLSID;
    self->j2c_outer = j2c_outer;
    CharStore_anon6___init(self);
    return self;
}

/* parcial: 1 TODO */
void CharStore_anon6_onClick(CharStore_anon6 *self, View * v) {
    J2C_TODO("metodo desconhecido", "finish");
}

