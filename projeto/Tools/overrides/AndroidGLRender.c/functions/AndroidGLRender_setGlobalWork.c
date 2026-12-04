/* No Android o setGlobalWork chama tm.Init(gw). No port, o game_boot.c (TCB_boot) ja chama TCBManajer_Init uma vez antes do
 * AndroidGLView_setGlobalWork e checa o retorno; chamar de novo aqui inicializaria o jogo duas vezes. Ate a correcao do cast com
 * seletor no j2c.py, a traducao gerava so "!ptr" (Init nunca era chamado aqui): este override mantem esse comportamento. */
void AndroidGLRender_setGlobalWork(AndroidGLRender *self, GlobalWork * globalWork) {
    (self->gw = globalWork);
    (self->_KeyguardManager = ((KeyguardManager *)(Context_getSystemService(globalWork->context, "keyguard"))));
}
