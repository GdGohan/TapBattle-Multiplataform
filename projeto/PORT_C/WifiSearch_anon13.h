/* j2c v4: WifiSearch_anon13 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON13_H
#define J2C_WIFISEARCH_ANON13_H

typedef struct WifiSearch_anon13 {
    int32_t __cls;
    WifiSearch *j2c_outer;
} WifiSearch_anon13;


void WifiSearch_anon13___init(WifiSearch_anon13 *self);
WifiSearch_anon13 *WifiSearch_anon13_new(WifiSearch *j2c_outer);
void WifiSearch_anon13_onCancel(WifiSearch_anon13 *self, DialogInterface * dialog);
#endif
