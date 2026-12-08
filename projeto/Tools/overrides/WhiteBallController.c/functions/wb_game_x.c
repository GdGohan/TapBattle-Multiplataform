/* Mesma conversao de AndroidGLView.onTouchEvent: pixel de tela -> coordenada do jogo. */
static int32_t wb_game_x(GlobalWork *gw, int32_t px) { return gw ? (int32_t)(px * gw->fScreenScale) - gw->iScreenOffsetX : px; }
