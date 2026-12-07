/* j2c v4: WifiSearch_anon4 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON4_H
#define J2C_WIFISEARCH_ANON4_H

typedef struct WifiSearch_anon4 {
    int32_t __cls;
    WifiSearch *j2c_outer;
    J2CList * devices;
} WifiSearch_anon4;


void WifiSearch_anon4___init(WifiSearch_anon4 *self);
WifiSearch_anon4 *WifiSearch_anon4_new(WifiSearch *j2c_outer, J2CList * j2c_cap_devices);
void WifiSearch_anon4_onClick(WifiSearch_anon4 *self, DialogInterface * dialog, int32_t which);
#endif
