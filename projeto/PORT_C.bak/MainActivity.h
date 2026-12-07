/* j2c v4: MainActivity (de MainActivity.java) */
#ifndef J2C_MAINACTIVITY_H
#define J2C_MAINACTIVITY_H

typedef struct MainActivity {
    int32_t __cls;
    BluetoothConnect * Bluetooth;
    BluetoothConnectionListener * _Bluetooth_bluetooth_connection_listener;
    Timer * _timer;
    J2CList * all_data;
    J2CList * bt_address;
    J2CList * bt_name;
    Button * button21;
    J2CList * connected_bt;
    EditText * edittext2;
    Intent * i;
    const char * imageName;
    const char * imagePath;
    ImageView * imageview1;
    double indicate;
    LinearLayout * linear1;
    LinearLayout * linear2;
    LinearLayout * linear3;
    ListView * listview1;
    J2CList * listview_only;
    J2CList * map_blue_mess;
    J2CMap * ne;
    Spinner * spinner1;
    Switch * switch1;
    TextView * textview1;
    const char * time;
    TimerTask * timer;
    double variable;
} MainActivity;


void MainActivity___init(MainActivity *self);
MainActivity *MainActivity_new(void);
void MainActivity_onCreate(MainActivity *self, Bundle * bundle);
void MainActivity_initialize(MainActivity *self, Bundle * bundle);
void MainActivity_initializeLogic(MainActivity *self);
void MainActivity__Get_paired_devices(MainActivity *self);
void MainActivity__radius_4(MainActivity *self, const char * str, const char * str2, double d, double d2, double d3, double d4, double d5, View * view);
void MainActivity_showMessage(MainActivity *self, const char * str);
int32_t MainActivity_getLocationX(MainActivity *self, View * view);
int32_t MainActivity_getLocationY(MainActivity *self, View * view);
int32_t MainActivity_getRandom(MainActivity *self, int32_t i2, int32_t i3);
J2CList * MainActivity_getCheckedItemPositionsToArray(MainActivity *self, ListView * listView);
float MainActivity_getDip(MainActivity *self, int32_t i2);
int32_t MainActivity_getDisplayWidthPixels(MainActivity *self);
int32_t MainActivity_getDisplayHeightPixels(MainActivity *self);
#endif
