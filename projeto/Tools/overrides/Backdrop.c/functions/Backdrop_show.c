void Backdrop_show(Backdrop *self, Drawable * d, bool animate) {
    (void)animate;   /* sem a troca suave: a imagem anterior ja pode ter sido liberada (ImageLoader) */
    ImageView_setImageDrawable(self->back, d);
}
