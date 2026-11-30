/* j2c v4: ClickEvent */
#include "j2c_all.h"

void ClickEvent___init(ClickEvent *self) {
    if (!self) return;
}

ClickEvent *ClickEvent_new(BluetoothSearch *j2c_outer) {
    ClickEvent *self = (ClickEvent *)J2C_OBJECT_CALLOC(1, sizeof(ClickEvent));
    if (!self) return NULL;
    self->__cls = ClickEvent_CLSID;
    self->j2c_outer = j2c_outer;
    ClickEvent___init(self);
    return self;
}

/* completo: 0 TODO */
void ClickEvent_onItemClick(ClickEvent *self, AdapterView * adapterView, View * view, int32_t i, int64_t j) {
    ListView * listView = ((ListView *)(adapterView));
    (self->j2c_outer->foundDevice = ((BluetoothDevice *)(((BluetoothDevice *)(J2CList_get(self->j2c_outer->aDeviceList, i))))));
    if (((self->j2c_outer->foundDevice != NULL) && (!self->j2c_outer->bClientwaiot))) {
        {
        if ((self->j2c_outer->server != NULL)) {
            {
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_Exception };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    BluetoothServerThread_clear(self->j2c_outer->server);
                    Thread_sleep(20);
                    J2C_ex_pop(&j2c_tf1);
                } else {
                    void *j2c_te1 = j2c_tf1.exc;
                    if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                        void * e = j2c_te1;
                        (void)e;
                    }
                }
            }
            BluetoothServerThread * unused = (self->j2c_outer->server = NULL);
            }
        }
        bool unused2 = (self->j2c_outer->bClientwaiot = true);
        BluetoothSearch_ClientStart(self->j2c_outer, self->j2c_outer->mContext, self->j2c_outer->foundDevice, self->j2c_outer->BtAdapter);
        }
    }
}

