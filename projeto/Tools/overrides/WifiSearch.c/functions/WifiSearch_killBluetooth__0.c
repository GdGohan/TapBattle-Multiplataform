extern AndroidGLView *g_net_view;
/* setResult(codigo) + finish(): fecha a tela e entrega o resultado ao jogo (touhouflowerstap.onActivityResult, requestCode 1). */
static void wifi_finish(WifiSearch *self, int32_t code) {
    if (self->bSearchEnd && !self->cancelBtn) return;
    (self->bSearchEnd = true);
    WifiSearch_releaseNetwork(self);
    if (self->loadingDialog != NULL && Dialog_isShowing(self->loadingDialog)) { Dialog_dismiss(self->loadingDialog); }
    UiOverlay_setBackHandler(NULL, NULL);
    UiRoot_dismissAll(UiOverlay_root());                         /* escolhas (servidor/cliente, IP) ainda abertas */
    UiRoot_setContentView(UiOverlay_root(), NULL);
    (self->cancelBtn = NULL); (self->retryBtn = NULL);
    GlobalWork *gw = (g_net_view != NULL) ? g_net_view->gw : NULL;
    if (gw == NULL) { return; }
    (gw->bRenderStop = false);
    if (code == (-1)) {
        (gw->iBluetoothOK = 1);
        j2c_virt_start_0((void *)(ConnectionManajer_getInstance()));
    } else {
        (gw->iBluetoothOK = (-1));
        j2c_virt_dispose_0((void *)(ConnectionManajer_getInstance()));
        ConnectionManajer_clearInstance();
    }
    (gw->bluetoothIntent = NULL);
}
void WifiSearch_killBluetooth__0(WifiSearch *self) { wifi_finish(self, 255); }
