Overlay * Overlay_create(Context * ctx, Nav * nav) {
    (void)ctx;
    /* MusicMenu/Picker/MenuStage montam a tela com Views/Drawables proprios (FxView, Slant, EqView...) que o toolkit de UI ainda nao cobre por inteiro:
     * abrir a camada hoje corrompe o heap. NULL = o menu cancela sozinho (comportamento anterior). TCB_MENUKIT=1 liga para desenvolvimento. */
    if (getenv("TCB_MENUKIT") == NULL) {
        return NULL;
    }
    return Overlay_new(NULL, nav);
}
