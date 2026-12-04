/* Multiplayer: no Android abre a Activity WifiSearch (startActivityForResult). Aqui a "Activity" roda no proprio processo: WifiSearch_onCreate monta a
 * tela (content view da sobreposicao de UI) e os dialogos; ao terminar, WifiSearch_killBluetooth entrega o resultado como touhouflowerstap.onActivityResult. */
AndroidGLView *g_net_view;
WifiSearch *g_net_wifi;   /* tela de busca aberta (teste automatico de LAN no PC: test_battle.c TCB_LAN) */
void AndroidGLView_BluetoothStart(AndroidGLView *self) {
    (self->gw->iBluetoothOK = 0);
    (self->gw->bRenderStop = true);
    g_net_view = self;
    WifiSearch * w = WifiSearch_new();
    g_net_wifi = w;
    WifiSearch_onCreate(w, NULL);
}
