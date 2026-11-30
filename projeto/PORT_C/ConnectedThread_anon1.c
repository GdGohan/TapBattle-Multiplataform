/* j2c v4: ConnectedThread_anon1 */
#include "j2c_all.h"

void ConnectedThread_anon1___init(ConnectedThread_anon1 *self) {
    if (!self) return;
}

ConnectedThread_anon1 *ConnectedThread_anon1_new(ConnectedThread *j2c_outer, int8_t * j2c_cap_bArr, int32_t j2c_cap_read) {
    ConnectedThread_anon1 *self = (ConnectedThread_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ConnectedThread_anon1));
    if (!self) return NULL;
    self->__cls = ConnectedThread_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->bArr = j2c_cap_bArr;
    self->read = j2c_cap_read;
    ConnectedThread_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void ConnectedThread_anon1_run(ConnectedThread_anon1 *self) {
    j2c_virt_onDataReceived_3((void *)(self->j2c_outer->listener), self->j2c_outer->tag, self->bArr, self->read);
}

