void ExtraModes_showFightCard(int32_t stage) {
    if (!ExtraModes_hasUI()) {
        (ExtraModes_pauseGame = false);
        (ExtraModes_cancelled = false);
        return;
    }
    (ExtraModes_pauseGame = true);
    (ExtraModes_cancelled = false);
    ExtraModes_ui((Runnable *)ExtraModes_anon12_new(stage));
}
