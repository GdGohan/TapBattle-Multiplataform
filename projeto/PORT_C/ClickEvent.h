/* j2c v4: ClickEvent (de BluetoothSearch.java) */
#ifndef J2C_CLICKEVENT_H
#define J2C_CLICKEVENT_H

typedef struct ClickEvent {
    int32_t __cls;
    BluetoothSearch *j2c_outer;
} ClickEvent;


void ClickEvent___init(ClickEvent *self);
ClickEvent *ClickEvent_new(BluetoothSearch *j2c_outer);
void ClickEvent_onItemClick(ClickEvent *self, AdapterView * adapterView, View * view, int32_t i, int64_t j);
#endif
