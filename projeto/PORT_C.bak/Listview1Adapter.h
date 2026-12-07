/* j2c v4: Listview1Adapter (de MainActivity.java) */
#ifndef J2C_LISTVIEW1ADAPTER_H
#define J2C_LISTVIEW1ADAPTER_H

typedef struct Listview1Adapter {
    int32_t __cls;
    MainActivity *j2c_outer;
    J2CList * _data;
} Listview1Adapter;


void Listview1Adapter___init(Listview1Adapter *self, J2CList * arrayList);
Listview1Adapter *Listview1Adapter_new(MainActivity *j2c_outer, J2CList * arrayList);
int32_t Listview1Adapter_getCount(Listview1Adapter *self);
J2CMap * Listview1Adapter_getItem(Listview1Adapter *self, int32_t i);
int64_t Listview1Adapter_getItemId(Listview1Adapter *self, int32_t i);
View * Listview1Adapter_getView(Listview1Adapter *self, int32_t i, View * view, ViewGroup * viewGroup);
#endif
