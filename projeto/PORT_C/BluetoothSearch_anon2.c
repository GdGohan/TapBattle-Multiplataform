/* j2c v4: BluetoothSearch_anon2 */
#include "j2c_all.h"

void BluetoothSearch_anon2___init(BluetoothSearch_anon2 *self) {
    if (!self) return;
}

BluetoothSearch_anon2 *BluetoothSearch_anon2_new(BluetoothSearch *j2c_outer) {
    BluetoothSearch_anon2 *self = (BluetoothSearch_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(BluetoothSearch_anon2));
    if (!self) return NULL;
    self->__cls = BluetoothSearch_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    BluetoothSearch_anon2___init(self);
    return self;
}

/* parcial: 5 TODO */
void BluetoothSearch_anon2_handleMessage(BluetoothSearch_anon2 *self, Message * message) {
    for (int32_t i = 0; (i < J2CList_size(self->j2c_outer->aDeviceList)); (i++)) {
        {
        ArrayAdapter_add(self->j2c_outer->nonPairedDeviceAdapter, ((BluetoothDevice *)(((BluetoothDevice *)(J2CList_get(self->j2c_outer->aDeviceList, i))))));
        }
    }
    if (self->j2c_outer->bRegisterReceiver) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2C_TODO("metodo inexistente", "BluetoothSearch.unregisterReceiver");
        bool unused = (self->j2c_outer->bRegisterReceiver = false);
        }
    }
    j2c_virt_dismiss_0((void *)(self->j2c_outer->loadingDialog));
    View_setEnabled(self->j2c_outer->cancelBtn, true);
    View_setEnabled(self->j2c_outer->retryBtn, true);
    ListView * listView = ((ListView *)(J2C_TODO("metodo inexistente", "BluetoothSearch.findViewById")));
    ListView_setOnItemClickListener(listView, (OnItemClickCb)j2c_tramp_OnItemClickCb_onItemClick_3, (void *)(ClickEvent_new(self->j2c_outer)));
    ListView_setAdapter(listView, self->j2c_outer->nonPairedDeviceAdapter);
    BluetoothSearch_ServerStart(self->j2c_outer, self->j2c_outer->mContext, self->j2c_outer->BtAdapter);
}

