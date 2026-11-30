/* j2c v4: ConnectedThread_anon2 */
#include "j2c_all.h"

void ConnectedThread_anon2___init(ConnectedThread_anon2 *self) {
    if (!self) return;
}

ConnectedThread_anon2 *ConnectedThread_anon2_new(ConnectedThread *j2c_outer, int8_t * j2c_cap_bArr) {
    ConnectedThread_anon2 *self = (ConnectedThread_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(ConnectedThread_anon2));
    if (!self) return NULL;
    self->__cls = ConnectedThread_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->bArr = j2c_cap_bArr;
    ConnectedThread_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void ConnectedThread_anon2_run(ConnectedThread_anon2 *self) {
    j2c_virt_onDataSent_2((void *)(self->j2c_outer->listener), self->j2c_outer->tag, self->bArr);
}

