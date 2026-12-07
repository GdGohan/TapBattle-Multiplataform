/* j2c v4: MainActivity_anon2 */
#include "j2c_all.h"

void MainActivity_anon2___init(MainActivity_anon2 *self) {
    if (!self) return;
}

MainActivity_anon2 *MainActivity_anon2_new(MainActivity *j2c_outer) {
    MainActivity_anon2 *self = (MainActivity_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(MainActivity_anon2));
    if (!self) return NULL;
    self->__cls = MainActivity_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    MainActivity_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void MainActivity_anon2_onItemSelected(MainActivity_anon2 *self, AdapterView * adapterView, View * view, int32_t i, int64_t j) {
    if ((i > 0)) {
        {
        BluetoothConnect_startConnection__0(self->j2c_outer->Bluetooth, self->j2c_outer->_Bluetooth_bluetooth_connection_listener, ((const char *)(((const char *)(J2CList_get(self->j2c_outer->bt_address, i))))), "Bluetooth");
        }
    }
}

/* completo: 0 TODO */
void MainActivity_anon2_onNothingSelected(MainActivity_anon2 *self, AdapterView * adapterView) {
}

