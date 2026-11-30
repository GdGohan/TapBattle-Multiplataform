/* j2c v4: CharStore_anon4 */
#include "j2c_all.h"

void CharStore_anon4___init(CharStore_anon4 *self) {
    if (!self) return;
}

CharStore_anon4 *CharStore_anon4_new(CharStore *j2c_outer) {
    CharStore_anon4 *self = (CharStore_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(CharStore_anon4));
    if (!self) return NULL;
    self->__cls = CharStore_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    CharStore_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void CharStore_anon4_onClick(CharStore_anon4 *self, View * v) {
    CharStore_getAward(self->j2c_outer);
}

