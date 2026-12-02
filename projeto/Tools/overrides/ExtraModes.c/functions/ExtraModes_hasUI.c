/* Os dialogos dos modos extras (menu de modos, Tournament, Mission 100, Events, tamanho de equipe) sao Dialog/View do Android;
 * o port os desenha com a camada de UI (ui_root.c / UiOverlay). O jogo espera a escolha num laco Thread.sleep: Thread_sleep bombeia a UI
 * (ap_sleep_hook). No navegador (Emscripten, sem thread nem ASYNCIFY) esse laco travaria a aba: la segue sem UI (modo Arcade). */
static bool ExtraModes_hasUI(void) {
#ifdef __EMSCRIPTEN__
    return false;
#else
    return true;
#endif
}
