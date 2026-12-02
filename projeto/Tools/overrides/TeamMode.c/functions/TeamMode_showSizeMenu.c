void TeamMode_showSizeMenu(void) {
    ExtraModes_loadConfig();
#ifdef __EMSCRIPTEN__
    /* sem thread/ASYNCIFY o laco de espera do jogo travaria a aba: escolhe "1 vs 1" (mesmo que tocar no primeiro botao) */
    (ExtraModes_cancelled = false);
    (TeamMode_size = 1);
    ExtraModes_done();
    return;
#endif
    (ExtraModes_pauseGame = true);
    (ExtraModes_cancelled = false);
    ExtraModes_ui((Runnable *)TeamMode_anon1_new());
}
