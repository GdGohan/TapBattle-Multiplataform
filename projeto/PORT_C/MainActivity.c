/* j2c v4: MainActivity */
#include "j2c_all.h"

void MainActivity___init(MainActivity *self) {
    if (!self) return;
}

MainActivity *MainActivity_new(void) {
    MainActivity *self = (MainActivity *)J2C_OBJECT_CALLOC(1, sizeof(MainActivity));
    if (!self) return NULL;
    self->__cls = MainActivity_CLSID;
    self->_timer = Timer_new();
    self->all_data = J2CList_new();
    self->bt_address = J2CList_new();
    self->bt_name = J2CList_new();
    self->connected_bt = J2CList_new();
    self->i = J2C_TODO("new de classe externa", "Intent");
    self->imageName = "";
    self->imagePath = "";
    self->indicate = 0.0;
    self->listview_only = J2CList_new();
    self->map_blue_mess = J2CList_new();
    self->ne = J2CMap_new();
    self->time = "";
    self->variable = 0.0;
    MainActivity___init(self);
    return self;
}

/* parcial: 4 TODO */
void MainActivity_onCreate(MainActivity *self, Bundle * bundle) {
    J2C_TODO("super sem base traduzida");
    J2C_TODO("metodo desconhecido", "setContentView");
    MainActivity_initialize(self, bundle);
    MainActivity_initializeLogic(self);
}

/* parcial: 42 TODO */
void MainActivity_initialize(MainActivity *self, Bundle * bundle) {
    (self->linear1 = ((LinearLayout *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->listview1 = ((ListView *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->linear3 = ((LinearLayout *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->switch1 = ((Switch *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->linear2 = ((LinearLayout *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->textview1 = ((TextView *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->spinner1 = ((Spinner *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->button21 = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->edittext2 = ((EditText *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->imageview1 = ((ImageView *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->Bluetooth = BluetoothConnect_new(self));
    J2C_TODO("metodo de objeto externo", "Switch.setOnCheckedChangeListener");
    J2C_TODO("metodo de objeto externo", "Spinner.setOnItemSelectedListener");
    View_setOnClickListener(self->button21, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(MainActivity_anon3_new(self)));
    View_setOnClickListener(self->imageview1, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(MainActivity_anon4_new(self)));
    (self->_Bluetooth_bluetooth_connection_listener = MainActivity_anon5_new(self));
}

/* parcial: 7 TODO */
void MainActivity_initializeLogic(MainActivity *self) {
    J2CList_add(self->bt_name, (void *)("choose device"));
    J2C_TODO("metodo de objeto externo", "Spinner.setAdapter");
    View_setVisibility(self->textview1, 8);
    if (BluetoothConnect_isBluetoothActivated(self->Bluetooth)) {
        {
        BluetoothConnect_readyConnection__0(self->Bluetooth, self->_Bluetooth_bluetooth_connection_listener, "Bluetooth");
        J2C_TODO("metodo de objeto externo", "Switch.setEnabled");
        }
    }
    J2C_TODO("API externa sem esse metodo", "ListView.setTranscriptMode");
    J2C_TODO("API externa sem esse metodo", "ListView.setStackFromBottom");
    ListView_setDivider(self->listview1, ((Drawable *)(NULL)), NULL);
    J2C_TODO("API externa sem esse metodo", "ListView.setDividerHeight");
    J2C_TODO("API externa sem esse metodo", "ListView.setSelector");
    MainActivity__radius_4(self, "#1565C0", "#FFFFFF", 0.0, 50.0, 50.0, 50.0, 50.0, self->linear2);
    MainActivity__radius_4(self, "#ffffff", "#ffffff", 0.0, 50.0, 50.0, 50.0, 50.0, self->switch1);
}

/* completo: 0 TODO */
void MainActivity__Get_paired_devices(MainActivity *self) {
    J2CList_clear(self->all_data);
    J2CList_clear(self->bt_name);
    J2CList_clear(self->bt_address);
    J2CList_add(self->bt_name, (void *)("choose device"));
    J2CList_add(self->bt_address, (void *)(J2C_strkeep(BluetoothController_STATE_NONE)));
    (self->timer = MainActivity_anon6_new(self));
    Timer_scheduleAtFixedRate(self->_timer, (Task)j2c_tramp_Task_run_0, (void *)(self->timer), 0, 2000);
}

/* completo: 0 TODO */
void MainActivity__radius_4(MainActivity *self, const char * str, const char * str2, double d, double d2, double d3, double d4, double d5, View * view) {
    GradientDrawable * gradientDrawable = GradientDrawable_new();
    GradientDrawable_setColor(gradientDrawable, Color_parseColor(str, NULL));
    GradientDrawable_setStroke(gradientDrawable, ((int32_t)(d)), Color_parseColor(str2, NULL));
    GradientDrawable_setCornerRadii(gradientDrawable, J2C_ARRLIT(float, 8, ((float)(((int32_t)(d2)))), ((float)(((int32_t)(d2)))), ((float)(((int32_t)(d3)))), ((float)(((int32_t)(d3)))), ((float)(((int32_t)(d4)))), ((float)(((int32_t)(d4)))), ((float)(((int32_t)(d5)))), ((float)(((int32_t)(d5))))));
    View_setBackground(view, gradientDrawable);
}

/* parcial: 1 TODO */
void MainActivity_showMessage(MainActivity *self, const char * str) {
    Toast_show(Toast_makeText(J2C_TODO("metodo desconhecido", "getApplicationContext"), str, 0));
}

/* completo: 0 TODO */
int32_t MainActivity_getLocationX(MainActivity *self, View * view) {
    int32_t * iArr = J2C_NEWARR(int32_t, 2);
    View_getLocationInWindow(view, iArr);
    return iArr[0];
}

/* completo: 0 TODO */
int32_t MainActivity_getLocationY(MainActivity *self, View * view) {
    int32_t * iArr = J2C_NEWARR(int32_t, 2);
    View_getLocationInWindow(view, iArr);
    return iArr[1];
}

/* parcial: 2 TODO */
int32_t MainActivity_getRandom(MainActivity *self, int32_t i2, int32_t i3) {
    return (J2C_TODO("metodo de objeto externo", "Random.nextInt") + i2);
}

/* parcial: 2 TODO */
J2CList * MainActivity_getCheckedItemPositionsToArray(MainActivity *self, ListView * listView) {
    J2CList * arrayList = J2CList_new();
    SparseBooleanArray * checkedItemPositions = J2C_TODO("API externa sem esse metodo", "ListView.getCheckedItemPositions");
    for (int32_t i2 = 0; (i2 < SparseBooleanArray_size(checkedItemPositions)); (i2++)) {
        {
        if (SparseBooleanArray_valueAt(checkedItemPositions, i2)) {
            {
            J2CList_add(arrayList, J2C_boxd(J2C_TODO("Java boxed static API", "Double.valueOf")));
            }
        }
        }
    }
    return arrayList;
}

/* parcial: 2 TODO */
float MainActivity_getDip(MainActivity *self, int32_t i2) {
    return TypedValue_applyDimension(1, ((float)(i2)), J2C_TODO("metodo de objeto sem tipo", "getDisplayMetrics"));
}

/* parcial: 3 TODO */
int32_t MainActivity_getDisplayWidthPixels(MainActivity *self) {
    return J2C_TODO("campo de objeto sem tipo", "widthPixels");
}

/* parcial: 3 TODO */
int32_t MainActivity_getDisplayHeightPixels(MainActivity *self) {
    return J2C_TODO("campo de objeto sem tipo", "heightPixels");
}

