/* parcial: 1 TODO */
Dialog * ExtraModes_newDialog(Context * ctx) {
    Dialog * d = Dialog_newTheme(ctx, 0);
    Window_addFlags(Dialog_getWindow(d), 1024);   /* Theme_Black_NoTitleBar_Fullscreen: ocupa a tela toda */
    Dialog_setCancelable(d, false);
    Dialog_setOnKeyListener(d, (OnDialogKeyCb)j2c_tramp_OnDialogKeyCb_onKey_3, (void *)(ExtraModes_anon1_new()));
    return d;
}
