/* j2c v4: WifiSearch_anon1 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON1_H
#define J2C_WIFISEARCH_ANON1_H

typedef struct WifiSearch_anon1 {
    int32_t __cls;
    WifiSearch *j2c_outer;
} WifiSearch_anon1;


void WifiSearch_anon1___init(WifiSearch_anon1 *self);
WifiSearch_anon1 *WifiSearch_anon1_new(WifiSearch *j2c_outer);
void WifiSearch_anon1_onIPSelected(WifiSearch_anon1 *self, InetAddress * selectedIP);
#endif
