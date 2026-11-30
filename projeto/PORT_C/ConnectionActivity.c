/* j2c v4: ConnectionActivity */
#include "j2c_all.h"

int32_t ConnectionActivity_PERMISSION_REQUEST_LOCATION;
void ConnectionActivity___init(ConnectionActivity *self) {
    if (!self) return;
}

ConnectionActivity *ConnectionActivity_new(void) {
    ConnectionActivity *self = (ConnectionActivity *)J2C_OBJECT_CALLOC(1, sizeof(ConnectionActivity));
    if (!self) return NULL;
    self->__cls = ConnectionActivity_CLSID;
    ConnectionActivity___init(self);
    return self;
}

/* parcial: 5 TODO */
void ConnectionActivity_onCreate(ConnectionActivity *self, Bundle * savedInstanceState) {
    J2C_TODO("super sem base traduzida");
    if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= J2C_TODO("campo de objeto sem tipo", "M"))) {
        {
        ConnectionActivity_checkLocationPermission(self);
        }
    } else {
        {
        ConnectionActivity_showConnectionChoiceDialog(self);
        }
    }
}

/* parcial: 8 TODO */
void ConnectionActivity_checkLocationPermission(ConnectionActivity *self) {
    if ((J2C_TODO("metodo desconhecido", "checkSelfPermission") != PackageManager_PERMISSION_GRANTED)) {
        {
        J2C_TODO("metodo desconhecido", "requestPermissions");
        }
    } else {
        {
        ConnectionActivity_showConnectionChoiceDialog(self);
        }
    }
}

/* completo: 0 TODO */
void ConnectionActivity_onRequestPermissionsResult(ConnectionActivity *self, int32_t requestCode, const char * * permissions, int32_t * grantResults) {
    if ((requestCode == ConnectionActivity_PERMISSION_REQUEST_LOCATION)) {
        {
        if (((J2C_ALEN(grantResults) > 0) && (grantResults[0] == PackageManager_PERMISSION_GRANTED))) {
            {
            ConnectionActivity_showConnectionChoiceDialog(self);
            }
        } else {
            {
            Toast_show(Toast_makeText(self, "Location permission is required to use Wi-Fi and Bluetooth", 1));
            }
        }
        }
    }
}

/* parcial: 6 TODO */
void ConnectionActivity_showConnectionChoiceDialog(ConnectionActivity *self) {
    AlertDialogBuilder * builder = AlertDialogBuilder_new(NULL);
    J2C_TODO("metodo de objeto sem tipo", "show");
}

void ConnectionActivity__clinit(void) {
    ConnectionActivity_PERMISSION_REQUEST_LOCATION = 1;
}

