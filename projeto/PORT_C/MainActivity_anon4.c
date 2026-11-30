/* j2c v4: MainActivity_anon4 */
#include "j2c_all.h"

void MainActivity_anon4___init(MainActivity_anon4 *self) {
    if (!self) return;
}

MainActivity_anon4 *MainActivity_anon4_new(MainActivity *j2c_outer) {
    MainActivity_anon4 *self = (MainActivity_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(MainActivity_anon4));
    if (!self) return NULL;
    self->__cls = MainActivity_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    MainActivity_anon4___init(self);
    return self;
}

/* parcial: 6 TODO */
void MainActivity_anon4_onClick(MainActivity_anon4 *self, View * view) {
    if (J2C_TODO("metodo de objeto sem tipo", "equals")) {
        {
        SketchwareUtil_showMessage(J2C_TODO("metodo inexistente", "MainActivity.getApplicationContext"), "enter message");
        return;
        }
    }
    BluetoothConnect_sendData(self->j2c_outer->Bluetooth, self->j2c_outer->_Bluetooth_bluetooth_connection_listener, J2C_TODO("metodo de objeto sem tipo", "toString"), "Bluetooth");
    TextView_setText(self->j2c_outer->edittext2, "");
}

