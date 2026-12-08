void Carousel_show(Carousel *self) {
    Carousel_loadStages(self);
    if ((J2CList_size(self->stages) == 0)) {
        {
        Log_w(MenuStage_TAG, "Config/BackNo.dac sem cenários: nada para escolher");
        ImageLoader_close(self->loader);
        MenuStage_complete((-1));
        return;
        }
    }
    (self->overlay = Overlay_create(self->ctx, Carousel_anon1_new(self)));
    if ((self->overlay == NULL)) {
        {
        ImageLoader_close(self->loader);
        MenuStage_complete((-1));
        return;
        }
    }
    Carousel_build(self, self->overlay->root);
    Overlay_show(self->overlay);
    MenuKit_playSound(self->ctx, "select_stage.ogg");
    Carousel_showStage(self, false);
}
