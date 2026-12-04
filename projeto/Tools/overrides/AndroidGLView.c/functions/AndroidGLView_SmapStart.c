/* Sala de musica: no Android e a Activity smap. Sem esta tela o jogo parava de desenhar (bRenderStop) e nunca voltava. */
void PortMenu_musicRoom(void);
void AndroidGLView_SmapStart(AndroidGLView *self) {
    (self->gw->iSmapEnd = 0);
    (self->gw->bRenderStop = true);
    PortMenu_musicRoom();
}
