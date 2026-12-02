void WifiSearch_onDestroy(WifiSearch *self) {
    if ((!self->bSearchEnd)) { WifiSearch_releaseNetwork(self); }
}
