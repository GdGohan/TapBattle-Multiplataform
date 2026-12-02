/* Os dialogos dos modos extras (menu de modos, Tournament, Mission 100, Events, tamanho de equipe) sao Dialog/View do Android;
 * o port os desenha com a camada de UI (ui_root.c / UiOverlay), a mesma do menu de multiplayer. */
static bool ExtraModes_hasUI(void) {
    return true;
}
