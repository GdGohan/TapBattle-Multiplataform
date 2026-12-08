void Screen_show(Screen *self) {
    Screen_loadTracks(self);
    if ((J2CList_size(self->tracks) == 0)) {
        {
        Log_w(MusicMenu_TAG, "Config/AudioSND.dac sem músicas");
        ImageLoader_close(self->loader);
        j2c_virt_onCancel_0((void *)(self->listener));
        j2c_virt_onClosed_0((void *)(self->listener));
        return;
        }
    }
    (self->overlay = Overlay_create(self->ctx, Screen_anon2_new(self)));
    if ((self->overlay == NULL)) {
        {
        ImageLoader_close(self->loader);
        j2c_virt_onCancel_0((void *)(self->listener));
        j2c_virt_onClosed_0((void *)(self->listener));
        return;
        }
    }
    Screen_build(self, self->overlay->root);
    Overlay_show(self->overlay);
    MenuKit_playSound(self->ctx, "select_music.ogg");
    ListView_setSelection(self->list, J2C_maxI(0, (self->cursor - 2)));
    if ((!(J2CList_size(self->gallery) == 0))) {
        Screen_shiftGallery(self, 0);
    } else {
        Backdrop_show(self->backdrop, GradientDrawable_vertical(0xFF0C8F0C, 0xFF065206), false);
    }
}
