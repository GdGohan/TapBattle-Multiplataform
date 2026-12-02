void TeamMode_showSizeMenu(void) {
    ExtraModes_loadConfig();
    (ExtraModes_pauseGame = true);
    (ExtraModes_cancelled = false);
    ExtraModes_ui((Runnable *)TeamMode_anon1_new());
}
