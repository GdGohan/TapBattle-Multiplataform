/* j2c v4: ConnectionActivity_anon1 */
#include "j2c_all.h"

void ConnectionActivity_anon1___init(ConnectionActivity_anon1 *self) {
    if (!self) return;
}

ConnectionActivity_anon1 *ConnectionActivity_anon1_new(ConnectionActivity *j2c_outer) {
    ConnectionActivity_anon1 *self = (ConnectionActivity_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ConnectionActivity_anon1));
    if (!self) return NULL;
    self->__cls = ConnectionActivity_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    ConnectionActivity_anon1___init(self);
    return self;
}

/* parcial: 4 TODO */
void ConnectionActivity_anon1_onClick(ConnectionActivity_anon1 *self, DialogInterface * dialog, int32_t which) {
    Intent * wifiIntent = J2C_TODO("new de classe externa", "Intent");
    J2C_TODO("metodo desconhecido", "startActivity");
    j2c_virt_dismiss_0((void *)(dialog));
    J2C_TODO("metodo desconhecido", "setResult");
    J2C_TODO("metodo desconhecido", "finish");
}

