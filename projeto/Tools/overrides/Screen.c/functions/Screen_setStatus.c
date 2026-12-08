void Screen_setStatus(Screen *self, const char * s) {
    TextView_setText(self->status, s);
}
