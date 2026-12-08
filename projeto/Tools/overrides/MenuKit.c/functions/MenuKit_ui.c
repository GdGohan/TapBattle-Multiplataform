Handler * MenuKit_ui(void) {
    if ((MenuKit_uiHandler == NULL)) {
        (MenuKit_uiHandler = Handler_new(Looper_getMainLooper()));
    }
    return MenuKit_uiHandler;
}
