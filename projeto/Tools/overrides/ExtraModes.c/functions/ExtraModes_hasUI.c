/* Os dialogos dos modos extras (Tournament / Mission 100 / Events) sao Android Dialog/View; o port em C ainda nao os desenha
 * (ExtraModes_ui e ExtraModes_buildModeMenu sao stubs). Sem UI ninguem libera pauseGame, e o laco de espera do jogo
 * (TCBManajer_loadMenu: for(mshow2...) Thread_sleep) travava para sempre ao tocar em Battle. Sem UI o jogo segue no modo normal (Arcade). */
static bool ExtraModes_hasUI(void) {
    return false;
}
