/* j2c v4: MainActivity_anon6_anon1 */
#include "j2c_all.h"

void MainActivity_anon6_anon1___init(MainActivity_anon6_anon1 *self) {
    if (!self) return;
}

MainActivity_anon6_anon1 *MainActivity_anon6_anon1_new(MainActivity_anon6 *j2c_outer) {
    MainActivity_anon6_anon1 *self = (MainActivity_anon6_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(MainActivity_anon6_anon1));
    if (!self) return NULL;
    self->__cls = MainActivity_anon6_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    MainActivity_anon6_anon1___init(self);
    return self;
}

/* parcial: 27 TODO */
void MainActivity_anon6_anon1_run(MainActivity_anon6_anon1 *self) {
    if (J2C_TODO("metodo de objeto sem tipo", "isBluetoothActivated")) {
        {
        J2C_TODO("metodo de objeto sem tipo", "getPairedDevices");
        (J2C_TODO("campo inexistente", "MainActivity_anon6_anon1.variable") = 0.0);
        int32_t i = 0;
        while (true) {
            {
            int32_t i2 = i;
            if ((i2 < J2C_TODO("metodo de objeto sem tipo", "size"))) {
                {
                J2C_TODO("metodo de objeto sem tipo", "add");
                J2C_TODO("metodo de objeto sem tipo", "add");
                MainActivity * access$0 = self;
                (access$0->variable = (access$0->variable + 1.0));
                J2C_TODO("metodo de objeto sem tipo", "setAdapter");
                J2C_TODO("API externa sem esse metodo", "ArrayAdapter.notifyDataSetChanged");
                J2C_TODO("metodo de objeto sem tipo", "cancel");
                (i = (i2 + 1));
                }
            } else {
                {
                return;
                }
            }
            }
        }
        }
    }
}

