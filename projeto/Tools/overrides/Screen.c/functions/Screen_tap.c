void Screen_tap(Screen *self, int32_t position) {
    if (((self->done || (position < 0)) || (position >= J2CList_size(self->tracks)))) {
        return;
    }
    Track * t = ((Track *)(J2CList_get(self->tracks, position)));
    (self->cursor = position);
    if ((!t->available)) {
        {
        (self->armed = (-1));
        Screen_stopPreview(self);
        Screen_setStatus(self, J2C_concat(J2C_concat(MenuKit_tr("File not found: ", "Arquivo não encontrado: "), t->file), ".ogg"));
        ListView_notifyDataSetChanged(self->list);
        return;
        }
    }
    if ((position == self->armed)) {
        {
        Screen_confirm(self, t);
        return;
        }
    }
    (self->armed = position);
    Screen_showGalleryFor(self, t);
    Screen_startPreview(self, t);
    ListView_notifyDataSetChanged(self->list);
}
