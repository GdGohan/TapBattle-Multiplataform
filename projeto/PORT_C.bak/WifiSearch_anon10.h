/* j2c v4: WifiSearch_anon10 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON10_H
#define J2C_WIFISEARCH_ANON10_H

typedef struct WifiSearch_anon10 {
    int32_t __cls;
    WifiSearch *j2c_outer;
    OnScreenKeyboard * kb;
} WifiSearch_anon10;


void WifiSearch_anon10___init(WifiSearch_anon10 *self);
WifiSearch_anon10 *WifiSearch_anon10_new(WifiSearch *j2c_outer, OnScreenKeyboard * j2c_cap_kb);
void WifiSearch_anon10_onClick(WifiSearch_anon10 *self, DialogInterface * dialog, int32_t which);
#endif
