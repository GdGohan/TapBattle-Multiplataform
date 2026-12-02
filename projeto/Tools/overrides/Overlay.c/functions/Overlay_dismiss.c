void Overlay_dismiss(Overlay *self) {
    if ((!self->shown)) {
        return;
    }
    (self->shown = false);
    if ((self->activity != NULL)) {
        Dialog * d = (Dialog *)self->activity;
        (self->activity = NULL);
        Dialog_dismiss(d);
    }
}
