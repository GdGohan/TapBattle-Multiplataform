/* j2c v4: WifiSearch_anon5_anon1 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON5_ANON1_H
#define J2C_WIFISEARCH_ANON5_ANON1_H

typedef struct WifiSearch_anon5_anon1 {
    int32_t __cls;
    WifiSearch_anon5 *j2c_outer;
    J2CList * devices;
    const char * subnet;
} WifiSearch_anon5_anon1;


void WifiSearch_anon5_anon1___init(WifiSearch_anon5_anon1 *self);
WifiSearch_anon5_anon1 *WifiSearch_anon5_anon1_new(WifiSearch_anon5 *j2c_outer, J2CList * j2c_cap_devices, const char * j2c_cap_subnet);
void WifiSearch_anon5_anon1_run(WifiSearch_anon5_anon1 *self);
#endif
