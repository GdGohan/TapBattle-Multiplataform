/* j2c v4: ConnectionActivity_anon2 */
#include "j2c_all.h"

void ConnectionActivity_anon2___init(ConnectionActivity_anon2 *self) {
    if (!self) return;
}

ConnectionActivity_anon2 *ConnectionActivity_anon2_new(ConnectionActivity *j2c_outer) {
    ConnectionActivity_anon2 *self = (ConnectionActivity_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(ConnectionActivity_anon2));
    if (!self) return NULL;
    self->__cls = ConnectionActivity_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    ConnectionActivity_anon2___init(self);
    return self;
}

/* parcial: 4 TODO */
void ConnectionActivity_anon2_onClick(ConnectionActivity_anon2 *self, DialogInterface * dialog, int32_t which) {
    (Utility_cm = ConnectionManajer_new());
    Intent * bluetoothIntent = J2C_TODO("new de classe externa", "Intent");
    J2C_TODO("metodo desconhecido", "startActivity");
    j2c_virt_dismiss_0((void *)(dialog));
    J2C_TODO("metodo desconhecido", "setResult");
    J2C_TODO("metodo desconhecido", "finish");
}

