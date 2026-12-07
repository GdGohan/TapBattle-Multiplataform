/* j2c v4: WifiSearch_anon2 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON2_H
#define J2C_WIFISEARCH_ANON2_H

typedef struct WifiSearch_anon2 {
    int32_t __cls;
    WifiSearch *j2c_outer;
    OnIPSelectedListener * listener;
    J2CList * validIPs;
} WifiSearch_anon2;


void WifiSearch_anon2___init(WifiSearch_anon2 *self);
WifiSearch_anon2 *WifiSearch_anon2_new(WifiSearch *j2c_outer, OnIPSelectedListener * j2c_cap_listener, J2CList * j2c_cap_validIPs);
void WifiSearch_anon2_onClick(WifiSearch_anon2 *self, DialogInterface * dialog, int32_t which);
#endif
