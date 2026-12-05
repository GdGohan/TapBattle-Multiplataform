/* completo: 0 TODO */
bool Picker_show(Picker *self) {
    if (J2CList_size(self->labels) == 0) return false;
    self->overlay = Overlay_create(self->ctx, Picker_anon1_new(self));
    if (self->overlay == NULL) return false;
    Picker_build(self, self->overlay->root);
    Overlay_show(self->overlay);
    return true;
}
