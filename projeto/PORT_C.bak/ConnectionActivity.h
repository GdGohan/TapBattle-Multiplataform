/* j2c v4: ConnectionActivity (de ConnectionActivity.java) */
#ifndef J2C_CONNECTIONACTIVITY_H
#define J2C_CONNECTIONACTIVITY_H

typedef struct ConnectionActivity {
    int32_t __cls;
} ConnectionActivity;

extern int32_t ConnectionActivity_PERMISSION_REQUEST_LOCATION;

void ConnectionActivity___init(ConnectionActivity *self);
ConnectionActivity *ConnectionActivity_new(void);
void ConnectionActivity_onCreate(ConnectionActivity *self, Bundle * savedInstanceState);
void ConnectionActivity_checkLocationPermission(ConnectionActivity *self);
void ConnectionActivity_onRequestPermissionsResult(ConnectionActivity *self, int32_t requestCode, const char * * permissions, int32_t * grantResults);
void ConnectionActivity_showConnectionChoiceDialog(ConnectionActivity *self);
void ConnectionActivity__clinit(void);
#endif
