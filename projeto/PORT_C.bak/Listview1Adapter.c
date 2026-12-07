/* j2c v4: Listview1Adapter */
#include "j2c_all.h"

void Listview1Adapter___init(Listview1Adapter *self, J2CList * arrayList) {
    if (!self) return;
    (self->_data = arrayList);
}

Listview1Adapter *Listview1Adapter_new(MainActivity *j2c_outer, J2CList * arrayList) {
    Listview1Adapter *self = (Listview1Adapter *)J2C_OBJECT_CALLOC(1, sizeof(Listview1Adapter));
    if (!self) return NULL;
    self->__cls = Listview1Adapter_CLSID;
    self->j2c_outer = j2c_outer;
    Listview1Adapter___init(self, arrayList);
    return self;
}

/* completo: 0 TODO */
int32_t Listview1Adapter_getCount(Listview1Adapter *self) {
    return J2CList_size(self->_data);
}

/* completo: 0 TODO */
J2CMap * Listview1Adapter_getItem(Listview1Adapter *self, int32_t i) {
    return ((J2CMap *)(J2CList_get(self->_data, i)));
}

/* completo: 0 TODO */
int64_t Listview1Adapter_getItemId(Listview1Adapter *self, int32_t i) {
    return ((int64_t)(i));
}

/* parcial: 13 TODO */
View * Listview1Adapter_getView(Listview1Adapter *self, int32_t i, View * view, ViewGroup * viewGroup) {
    LayoutInflater * layoutInflater = J2C_TODO("metodo inexistente", "MainActivity.getLayoutInflater");
    if ((view == NULL)) {
        {
        (view = J2C_TODO("metodo de objeto externo", "LayoutInflater.inflate"));
        }
    }
    TextView_setText(((TextView *)(View_findViewById(view, J2C_TODO("metodo de objeto sem tipo", "getIdentifier")))), j2c_virt_toString_0((void *)(((void *)(J2CMap_get(((J2CMap *)(((J2CMap *)(J2CList_get(self->j2c_outer->map_blue_mess, i))))), ((const void *)("a"))))))));
    LinearLayout_setGravity(((LinearLayout *)(View_findViewById(view, J2C_TODO("metodo de objeto sem tipo", "getIdentifier")))), 5);
    MainActivity__radius_4(self->j2c_outer, "#E0E0E0", "#1565C0", 8.0, 25.0, 25.0, 0.0, 25.0, ((LinearLayout *)(View_findViewById(view, J2C_TODO("metodo de objeto sem tipo", "getIdentifier")))));
    return view;
}

