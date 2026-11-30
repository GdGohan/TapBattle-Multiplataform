/* j2c v4: BluetoothSearch_anon1 */
#include "j2c_all.h"

void BluetoothSearch_anon1___init(BluetoothSearch_anon1 *self) {
    if (!self) return;
}

BluetoothSearch_anon1 *BluetoothSearch_anon1_new(BluetoothSearch *j2c_outer) {
    BluetoothSearch_anon1 *self = (BluetoothSearch_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothSearch_anon1));
    if (!self) return NULL;
    self->__cls = BluetoothSearch_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    BluetoothSearch_anon1___init(self);
    return self;
}

/* parcial: 4 TODO */
void BluetoothSearch_anon1_onReceive(BluetoothSearch_anon1 *self, Context * context, Intent * intent) {
    const char * action = J2C_TODO("metodo de objeto externo", "Intent.getAction");
    if (Str_eq("android.bluetooth.adapter.action.DISCOVERY_STARTED", action)) {
        {
        bool unused = (self->j2c_outer->bDeviceSearch = true);
        }
    }
    if (Str_eq("android.bluetooth.device.action.FOUND", action)) {
        {
        bool z = false;
        BluetoothDevice * bluetoothDevice = ((BluetoothDevice *)(J2C_TODO("metodo de objeto externo", "Intent.getParcelableExtra")));
        if ((J2C_TODO("metodo de objeto externo", "BluetoothDevice.getName") != NULL)) {
            {
            int32_t i = 0;
            while (true) {
                {
                if ((i >= J2CList_size(self->j2c_outer->aDeviceList))) {
                    {
                    break;
                    }
                } else if (((BluetoothDevice *)(((BluetoothDevice *)(J2CList_get(self->j2c_outer->aDeviceList, i)))))) {
                    {
                    (z = true);
                    break;
                    }
                } else {
                    {
                    (i++);
                    }
                }
                }
            }
            if ((!z)) {
                {
                J2CList_add(self->j2c_outer->aDeviceList, (void *)(bluetoothDevice));
                }
            }
            }
        }
        }
    }
    if (Str_eq("android.bluetooth.device.action.NAME_CHANGED", action)) {
        {
        BluetoothDevice * bluetoothDevice2 = ((BluetoothDevice *)(J2C_TODO("metodo de objeto externo", "Intent.getParcelableExtra")));
        bool z2 = false;
        int32_t i2 = 0;
        while (true) {
            {
            if ((i2 >= J2CList_size(self->j2c_outer->aDeviceList))) {
                {
                break;
                }
            } else if (((BluetoothDevice *)(((BluetoothDevice *)(J2CList_get(self->j2c_outer->aDeviceList, i2)))))) {
                {
                (z2 = true);
                break;
                }
            } else {
                {
                (i2++);
                }
            }
            }
        }
        if ((!z2)) {
            {
            J2CList_add(self->j2c_outer->aDeviceList, (void *)(bluetoothDevice2));
            }
        }
        }
    }
    if (Str_eq("android.bluetooth.adapter.action.DISCOVERY_FINISHED", action)) {
        {
        Handler_sendMessageJ(self->j2c_outer->searchHandler, Message_newJ());
        }
    }
}

