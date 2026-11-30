/* j2c v4: WifiSearch_anon10 */
#include "j2c_all.h"

void WifiSearch_anon10___init(WifiSearch_anon10 *self) {
    if (!self) return;
}

WifiSearch_anon10 *WifiSearch_anon10_new(WifiSearch *j2c_outer, EditText * j2c_cap_input, EditText * j2c_cap_inputNumero) {
    WifiSearch_anon10 *self = (WifiSearch_anon10 *)J2C_OBJECT_CALLOC(1, sizeof(WifiSearch_anon10));
    if (!self) return NULL;
    self->__cls = WifiSearch_anon10_CLSID;
    self->j2c_outer = j2c_outer;
    self->input = j2c_cap_input;
    self->inputNumero = j2c_cap_inputNumero;
    WifiSearch_anon10___init(self);
    return self;
}

/* parcial: 6 TODO */
void WifiSearch_anon10_onClick(WifiSearch_anon10 *self, DialogInterface * dialog, int32_t which) {
    const char * text = J2C_TODO("metodo de objeto sem tipo", "toString");
    const char * port = J2C_TODO("metodo de objeto sem tipo", "toString");
    const char * ip = (((text == NULL) || Str_isEmpty(text)) ? WifiSearch_ServerOnline : Str_trim(text));
    (WifiSearch_portInt = ((((port == NULL) || Str_isEmpty(port)) || (!J2C_TODO("String.matches"))) ? WifiSearch_portInt : ((int32_t)(J2C_parseIntRadix((const char *)(port), (int32_t)(10))))));
    if (((ip == NULL) || Str_isEmpty(ip))) {
        {
        (self->j2c_outer->bDeviceSearch = false);
        View_setEnabled(self->j2c_outer->cancelBtn, true);
        View_setEnabled(self->j2c_outer->retryBtn, true);
        }
    } else {
        {
        (OnlineLobbyClient_server = J2C_strkeep((Str_contains(ip, "://") ? Str_sub(ip, (Str_indexOf(ip, "://") + 3)) : ip)));
        (OnlineLobbyClient_port = WifiSearch_portInt);
        Intent * bluetoothIntent = J2C_TODO("new de classe externa", "Intent");
        J2C_TODO("metodo desconhecido", "startActivity");
        }
    }
    j2c_virt_dismiss_0((void *)(dialog));
}

