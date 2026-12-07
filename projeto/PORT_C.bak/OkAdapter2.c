/* j2c v4: OkAdapter2 */
#include "j2c_all.h"

void OkAdapter2___init(OkAdapter2 *self) {
    if (!self) return;
}

OkAdapter2 *OkAdapter2_new(BluetoothSearch *j2c_outer) {
    OkAdapter2 *self = (OkAdapter2 *)J2C_OBJECT_CALLOC(1, sizeof(OkAdapter2));
    if (!self) return NULL;
    self->__cls = OkAdapter2_CLSID;
    self->j2c_outer = j2c_outer;
    OkAdapter2___init(self);
    return self;
}

/* completo: 0 TODO */
void OkAdapter2_onClick(OkAdapter2 *self, DialogInterface * dialogInterface, int32_t i) {
    if (((-1) == i)) {
        {
        BluetoothSearch_killBluetooth__0(self->j2c_outer);
        }
    }
}

