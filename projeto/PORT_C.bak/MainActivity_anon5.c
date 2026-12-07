/* j2c v4: MainActivity_anon5 */
#include "j2c_all.h"

void MainActivity_anon5___init(MainActivity_anon5 *self) {
    if (!self) return;
}

MainActivity_anon5 *MainActivity_anon5_new(MainActivity *j2c_outer) {
    MainActivity_anon5 *self = (MainActivity_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(MainActivity_anon5));
    if (!self) return NULL;
    self->__cls = MainActivity_anon5_CLSID;
    self->j2c_outer = j2c_outer;
    MainActivity_anon5___init(self);
    return self;
}

/* parcial: 1 TODO */
void MainActivity_anon5_onConnected(MainActivity_anon5 *self, const char * str, J2CMap * hashMap) {
    J2CList_clear(self->j2c_outer->connected_bt);
    J2CList_add(self->j2c_outer->connected_bt, (void *)(hashMap));
    J2C_TODO("metodo de objeto externo", "Spinner.setVisibility");
    View_setVisibility(self->j2c_outer->textview1, 0);
    TextView_setText(self->j2c_outer->textview1, j2c_virt_toString_0((void *)(((void *)(J2CMap_get(((J2CMap *)(((J2CMap *)(J2CList_get(self->j2c_outer->connected_bt, 0))))), ((const void *)("name"))))))));
}

/* parcial: 2 TODO */
void MainActivity_anon5_onDataReceived(MainActivity_anon5 *self, const char * str, int8_t * bArr, int32_t i) {
    const char * str2 = Str_fromBytesRange(bArr, 0, i);
    J2CMap * hashMap = J2CMap_new();
    J2CMap_putK(hashMap, ((const void *)((void *)("a"))), (void *)((void *)(J2C_strkeep(str2))), J2C_K_PTR);
    J2CList_add(self->j2c_outer->map_blue_mess, (void *)(hashMap));
    ListView_setAdapter(self->j2c_outer->listview1, Listview1Adapter_new(self->j2c_outer, self->j2c_outer->map_blue_mess));
    J2C_TODO("metodo de objeto externo", "BaseAdapter.notifyDataSetChanged");
}

/* parcial: 2 TODO */
void MainActivity_anon5_onDataSent(MainActivity_anon5 *self, const char * str, int8_t * bArr) {
    const char * str2 = Str_fromBytes(bArr);
    J2CMap * hashMap = J2CMap_new();
    J2CMap_putK(hashMap, ((const void *)((void *)("a"))), (void *)((void *)(J2C_strkeep(str2))), J2C_K_PTR);
    J2CList_add(self->j2c_outer->map_blue_mess, (void *)(hashMap));
    ListView_setAdapter(self->j2c_outer->listview1, Listview1Adapter_new(self->j2c_outer, self->j2c_outer->map_blue_mess));
    J2C_TODO("metodo de objeto externo", "BaseAdapter.notifyDataSetChanged");
}

/* parcial: 2 TODO */
void MainActivity_anon5_onConnectionError(MainActivity_anon5 *self, const char * str, const char * str2, const char * str3) {
    SketchwareUtil_showMessage(J2C_TODO("metodo inexistente", "MainActivity.getApplicationContext"), str3);
    J2C_TODO("metodo de objeto externo", "Spinner.setVisibility");
    View_setVisibility(self->j2c_outer->textview1, 8);
}

/* parcial: 2 TODO */
void MainActivity_anon5_onConnectionStopped(MainActivity_anon5 *self, const char * str) {
    SketchwareUtil_showMessage(J2C_TODO("metodo inexistente", "MainActivity.getApplicationContext"), J2C_concat(str, " stopped"));
    J2C_TODO("metodo de objeto externo", "Spinner.setVisibility");
    View_setVisibility(self->j2c_outer->textview1, 8);
}

