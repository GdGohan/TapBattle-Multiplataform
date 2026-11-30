/* j2c v4: BluetoothsearchActivity */
#include "j2c_all.h"

void BluetoothsearchActivity___init(BluetoothsearchActivity *self) {
    if (!self) return;
}

BluetoothsearchActivity *BluetoothsearchActivity_new(void) {
    BluetoothsearchActivity *self = (BluetoothsearchActivity *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothsearchActivity));
    if (!self) return NULL;
    self->__cls = BluetoothsearchActivity_CLSID;
    self->i = J2C_TODO("new de classe externa", "Intent");
    BluetoothsearchActivity___init(self);
    return self;
}

/* parcial: 5 TODO */
void BluetoothsearchActivity_onCreate(BluetoothsearchActivity *self, Bundle * bundle) {
    J2C_TODO("super sem base traduzida");
    J2C_TODO("metodo desconhecido", "setContentView");
    BluetoothsearchActivity_initialize(self, bundle);
    BluetoothsearchActivity_initializeLogic(self);
}

/* completo: 0 TODO */
void BluetoothsearchActivity_initialize(BluetoothsearchActivity *self, Bundle * bundle) {
}

/* completo: 0 TODO */
void BluetoothsearchActivity_initializeLogic(BluetoothsearchActivity *self) {
}

/* parcial: 1 TODO */
void BluetoothsearchActivity_showMessage(BluetoothsearchActivity *self, const char * str) {
    Toast_show(Toast_makeText(J2C_TODO("metodo desconhecido", "getApplicationContext"), str, 0));
}

/* completo: 0 TODO */
int32_t BluetoothsearchActivity_getLocationX(BluetoothsearchActivity *self, View * view) {
    int32_t * iArr = J2C_NEWARR(int32_t, 2);
    View_getLocationInWindow(view, iArr);
    return iArr[0];
}

/* completo: 0 TODO */
int32_t BluetoothsearchActivity_getLocationY(BluetoothsearchActivity *self, View * view) {
    int32_t * iArr = J2C_NEWARR(int32_t, 2);
    View_getLocationInWindow(view, iArr);
    return iArr[1];
}

/* parcial: 2 TODO */
int32_t BluetoothsearchActivity_getRandom(BluetoothsearchActivity *self, int32_t i2, int32_t i3) {
    return (J2C_TODO("metodo de objeto externo", "Random.nextInt") + i2);
}

/* parcial: 2 TODO */
J2CList * BluetoothsearchActivity_getCheckedItemPositionsToArray(BluetoothsearchActivity *self, ListView * listView) {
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
float BluetoothsearchActivity_getDip(BluetoothsearchActivity *self, int32_t i2) {
    return TypedValue_applyDimension(1, ((float)(i2)), J2C_TODO("metodo de objeto sem tipo", "getDisplayMetrics"));
}

/* parcial: 3 TODO */
int32_t BluetoothsearchActivity_getDisplayWidthPixels(BluetoothsearchActivity *self) {
    return J2C_TODO("campo de objeto sem tipo", "widthPixels");
}

/* parcial: 3 TODO */
int32_t BluetoothsearchActivity_getDisplayHeightPixels(BluetoothsearchActivity *self) {
    return J2C_TODO("campo de objeto sem tipo", "heightPixels");
}

