/* Camada em tela cheia: vira um Dialog FULLSCREEN sem escurecer, na sobreposicao de UI. O Dialog fica guardado em `activity` (campo sem uso aqui). */
void Overlay_show(Overlay *self) {
    if (self->shown) {
        return;
    }
    (self->shown = true);
    Dialog * d = Dialog_new(NULL);
    Window_addFlags(Dialog_getWindow(d), 1024);
    Dialog_setContentView(d, self->root);
    Dialog_setCancelable(d, false);
    Dialog_show(d);
    (self->activity = (Activity *)d);
    View_requestFocus(self->root);
    View_post(self->root, (Task)j2c_tramp_Task_run_0, (void *)(Overlay_anon3_new(self)));
}
