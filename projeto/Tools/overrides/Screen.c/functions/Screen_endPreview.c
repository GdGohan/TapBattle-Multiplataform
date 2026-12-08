void Screen_endPreview(Screen *self) {
    Screen_stopPreview(self);
    if (((self->armed >= 0) && (self->armed < J2CList_size(self->tracks)))) {
        {
        Screen_setStatus(self, J2C_concat(MenuKit_tr("Tap again to select: ", "Toque de novo para escolher: "), ((Track *)(J2CList_get(self->tracks, self->armed)))->name));
        }
    }
    ListView_notifyDataSetChanged(self->list);
}
