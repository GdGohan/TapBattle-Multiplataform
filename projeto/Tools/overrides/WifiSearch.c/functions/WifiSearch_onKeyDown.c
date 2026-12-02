bool WifiSearch_onKeyDown(WifiSearch *self, int32_t i, KeyEvent * keyEvent) {
    (void)keyEvent;
    if (((i != 4) && (i != 82))) { return false; }
    if ((!self->bSearchEnd)) { WifiSearch_killBluetooth__1(self, 255); }
    return true;
}
