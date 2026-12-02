bool WifiSearch_dispatchKeyEvent(WifiSearch *self, KeyEvent * keyEvent) {
    if (((KeyEvent_getAction(keyEvent) != WifiSearch_REQUEST_ENABLE_NETWORK) || (KeyEvent_getKeyCode(keyEvent) != 4))) { return false; }
    if ((!self->bSearchEnd)) { WifiSearch_killBluetooth__1(self, 255); }
    return true;
}
