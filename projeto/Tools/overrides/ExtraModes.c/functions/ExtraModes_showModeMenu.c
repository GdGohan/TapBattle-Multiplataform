void ExtraModes_showModeMenu(void) {
    ExtraModes_loadConfig();
    if (!ExtraModes_hasUI()) {
        ExtraModes_reset();
        (ExtraModes_pauseGame = false);
        (ExtraModes_cancelled = false);
        return;
    }
    (ExtraModes_pauseGame = true);
    (ExtraModes_cancelled = false);
    ExtraModes_reset();
    ExtraModes_ui(J2C_TODO("classe anonima", "Runnable"));
}
