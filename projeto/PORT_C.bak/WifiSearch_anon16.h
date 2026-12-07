/* j2c v4: WifiSearch_anon16 (de WifiSearch.java) */
#ifndef J2C_WIFISEARCH_ANON16_H
#define J2C_WIFISEARCH_ANON16_H

typedef struct WifiSearch_anon16 {
    int32_t __cls;
    WifiSearch *j2c_outer;
    OnScreenKeyboard * kb;
} WifiSearch_anon16;


void WifiSearch_anon16___init(WifiSearch_anon16 *self);
WifiSearch_anon16 *WifiSearch_anon16_new(WifiSearch *j2c_outer, OnScreenKeyboard * j2c_cap_kb);
void WifiSearch_anon16_onClick(WifiSearch_anon16 *self, DialogInterface * dialog, int32_t which);
#endif
