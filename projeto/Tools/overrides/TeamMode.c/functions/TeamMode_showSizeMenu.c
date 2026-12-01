void TeamMode_showSizeMenu(void) {
    /* Port: o menu de tamanho de equipe e um Dialog/View do Android (ExtraModes_ui), que o port nao desenha (mesma
     * situacao de ExtraModes_showModeMenu / ExtraModes_hasUI). Sem UI ninguem chamava ExtraModes_done(), e o laco de
     * TCBManajer_loadMenu (for (mshow2...) Thread_sleep) travava a thread do jogo para sempre ao entrar no
     * Treinamento (playmode 2) e no Modo de Equipe. Sem UI: o mesmo que tocar no primeiro botao, "1 vs 1"
     * (TeamMode_anon2_run com nn = 1 -> ExtraModes_done). */
    ExtraModes_loadConfig();
    (ExtraModes_cancelled = false);
    (TeamMode_size = 1);
    ExtraModes_done();
}
