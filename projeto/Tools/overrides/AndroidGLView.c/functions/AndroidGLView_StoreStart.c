/* Loja (Activity CharStore): no Android e uma tela propria; aqui e PortMenu.store. */
void PortMenu_store(void);
void AndroidGLView_StoreStart(AndroidGLView *self) {
    (self->gw->iSmapEnd = 0);
    (self->gw->bRenderStop = true);
    PortMenu_store();
}
