/* PSP (sem toque): iMarkVisible == 1 e o estado em que o jogo tira os botoes do gamepad da tela (choque de poderes, cenas da luta). */
bool Utility_battleCursor(void) {
    return !ap_plat_has_touch() && TCBManajer_bGameStart && (TCBManajer_iMarkVisible == 1);
}
