/* j2c v4: WifiSearch_anon3 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON3_H
#define J2C_WIFISEARCH_ANON3_H

typedef struct WifiSearch_anon3 {
    int32_t __cls;
    WifiSearch *j2c_outer;
    OnIPSelectedListener * listener;
} WifiSearch_anon3;


void WifiSearch_anon3___init(WifiSearch_anon3 *self);
WifiSearch_anon3 *WifiSearch_anon3_new(WifiSearch *j2c_outer, OnIPSelectedListener * j2c_cap_listener);
void WifiSearch_anon3_onClick(WifiSearch_anon3 *self, DialogInterface * dialog, int32_t which);
#endif
