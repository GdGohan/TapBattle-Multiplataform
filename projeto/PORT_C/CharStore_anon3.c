/* j2c v4: CharStore_anon3 */
#include "j2c_all.h"

void CharStore_anon3___init(CharStore_anon3 *self) {
    if (!self) return;
}

CharStore_anon3 *CharStore_anon3_new(CharStore *j2c_outer) {
    CharStore_anon3 *self = (CharStore_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(CharStore_anon3));
    if (!self) return NULL;
    self->__cls = CharStore_anon3_CLSID;
    self->j2c_outer = j2c_outer;
    CharStore_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void CharStore_anon3_run(CharStore_anon3 *self) {
    if ((self->j2c_outer->tvZeni != NULL)) {
        TextView_setText(self->j2c_outer->tvZeni, J2C_concat(Str_valueOfD((double)(TCBManajer_Zeni)), " Ƶ"));
    }
}

