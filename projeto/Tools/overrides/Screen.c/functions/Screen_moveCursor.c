void Screen_moveCursor(Screen *self, int32_t delta) {
    if (self->done) {
        return;
    }
    int32_t n = J2CList_size(self->tracks);
    (self->cursor = ((((self->cursor + delta) % n) + n) % n));
    MenuKit_sfx(self->ctx, "menu_move.ogg");
    ListView_notifyDataSetChanged(self->list);
    ListView_smoothScrollToPosition(self->list, self->cursor);
}
