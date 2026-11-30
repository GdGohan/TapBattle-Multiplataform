/* j2c v4: MainActivity_anon5 (de MainActivity.java) */
#ifndef J2C_MAINACTIVITY_ANON5_H
#define J2C_MAINACTIVITY_ANON5_H

typedef struct MainActivity_anon5 {
    int32_t __cls;
    MainActivity *j2c_outer;
} MainActivity_anon5;


void MainActivity_anon5___init(MainActivity_anon5 *self);
MainActivity_anon5 *MainActivity_anon5_new(MainActivity *j2c_outer);
void MainActivity_anon5_onConnected(MainActivity_anon5 *self, const char * str, J2CMap * hashMap);
void MainActivity_anon5_onDataReceived(MainActivity_anon5 *self, const char * str, int8_t * bArr, int32_t i);
void MainActivity_anon5_onDataSent(MainActivity_anon5 *self, const char * str, int8_t * bArr);
void MainActivity_anon5_onConnectionError(MainActivity_anon5 *self, const char * str, const char * str2, const char * str3);
void MainActivity_anon5_onConnectionStopped(MainActivity_anon5 *self, const char * str);
#endif
