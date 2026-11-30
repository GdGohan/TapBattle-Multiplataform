/* j2c v4: WifiSearch_anon12 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON12_H
#define J2C_WIFISEARCH_ANON12_H

typedef struct WifiSearch_anon12 {
    int32_t __cls;
    WifiSearch *j2c_outer;
    const char * str;
} WifiSearch_anon12;


void WifiSearch_anon12___init(WifiSearch_anon12 *self);
WifiSearch_anon12 *WifiSearch_anon12_new(WifiSearch *j2c_outer, const char * j2c_cap_str);
void WifiSearch_anon12_run(WifiSearch_anon12 *self);
#endif
