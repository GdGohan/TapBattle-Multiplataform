/* j2c v4: OkAdapter2 (de BluetoothSearch.java) */
#ifndef J2C_OKADAPTER2_H
#define J2C_OKADAPTER2_H

typedef struct OkAdapter2 {
    int32_t __cls;
    BluetoothSearch *j2c_outer;
} OkAdapter2;


void OkAdapter2___init(OkAdapter2 *self);
OkAdapter2 *OkAdapter2_new(BluetoothSearch *j2c_outer);
void OkAdapter2_onClick(OkAdapter2 *self, DialogInterface * dialogInterface, int32_t i);
#endif
