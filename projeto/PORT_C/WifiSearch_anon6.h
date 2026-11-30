/* j2c v4: WifiSearch_anon6 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON6_H
#define J2C_WIFISEARCH_ANON6_H

typedef struct WifiSearch_anon6 {
    int32_t __cls;
    WifiSearch *j2c_outer;
} WifiSearch_anon6;


void WifiSearch_anon6___init(WifiSearch_anon6 *self);
WifiSearch_anon6 *WifiSearch_anon6_new(WifiSearch *j2c_outer);
void WifiSearch_anon6_onClick(WifiSearch_anon6 *self, DialogInterface * dialog, int32_t which);
#endif
