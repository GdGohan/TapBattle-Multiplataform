static bool wifi_back(const KeyEvent *e, void *u) {              /* BACK/MENU: igual ao onKeyDown da Activity */
    WifiSearch *self = (WifiSearch *)u;
    if (e->action == KeyEvent_ACTION_DOWN && (e->keyCode == 4 || e->keyCode == 82)) { WifiSearch_onKeyDown(self, e->keyCode, (KeyEvent *)e); return true; }
    return false;                                               /* D-pad/OK: navegacao normal da UI */
}
