void Backdrop_stop(Backdrop *self) {
    ImageView_setImageDrawable(self->back, NULL);
}
