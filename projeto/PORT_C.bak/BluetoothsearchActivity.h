/* j2c v4: BluetoothsearchActivity (de BluetoothsearchActivity.java) */
#ifndef J2C_BLUETOOTHSEARCHACTIVITY_H
#define J2C_BLUETOOTHSEARCHACTIVITY_H

typedef struct BluetoothsearchActivity {
    int32_t __cls;
    Intent * i;
} BluetoothsearchActivity;


void BluetoothsearchActivity___init(BluetoothsearchActivity *self);
BluetoothsearchActivity *BluetoothsearchActivity_new(void);
void BluetoothsearchActivity_onCreate(BluetoothsearchActivity *self, Bundle * bundle);
void BluetoothsearchActivity_initialize(BluetoothsearchActivity *self, Bundle * bundle);
void BluetoothsearchActivity_initializeLogic(BluetoothsearchActivity *self);
void BluetoothsearchActivity_showMessage(BluetoothsearchActivity *self, const char * str);
int32_t BluetoothsearchActivity_getLocationX(BluetoothsearchActivity *self, View * view);
int32_t BluetoothsearchActivity_getLocationY(BluetoothsearchActivity *self, View * view);
int32_t BluetoothsearchActivity_getRandom(BluetoothsearchActivity *self, int32_t i2, int32_t i3);
J2CList * BluetoothsearchActivity_getCheckedItemPositionsToArray(BluetoothsearchActivity *self, ListView * listView);
float BluetoothsearchActivity_getDip(BluetoothsearchActivity *self, int32_t i2);
int32_t BluetoothsearchActivity_getDisplayWidthPixels(BluetoothsearchActivity *self);
int32_t BluetoothsearchActivity_getDisplayHeightPixels(BluetoothsearchActivity *self);
#endif
