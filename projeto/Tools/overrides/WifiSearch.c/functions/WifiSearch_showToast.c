void WifiSearch_showToast(WifiSearch *self, const char * str) {
    (void)self;
    Toast_show(Toast_makeText(NULL, str, 0));
}
