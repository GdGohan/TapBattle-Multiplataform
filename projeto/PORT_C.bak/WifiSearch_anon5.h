/* j2c v4: WifiSearch_anon5 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON5_H
#define J2C_WIFISEARCH_ANON5_H

typedef struct WifiSearch_anon5 {
    int32_t __cls;
    WifiSearch *j2c_outer;
} WifiSearch_anon5;


void WifiSearch_anon5___init(WifiSearch_anon5 *self);
WifiSearch_anon5 *WifiSearch_anon5_new(WifiSearch *j2c_outer);
void WifiSearch_anon5_onIPSelected(WifiSearch_anon5 *self, InetAddress * inetAddress);
#endif
