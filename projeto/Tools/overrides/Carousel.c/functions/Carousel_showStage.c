void Carousel_showStage(Carousel *self, bool animate) {
    Stage * s = ((Stage *)(J2CList_get(self->stages, self->index)));
    TextView_setText(self->title, s->name);
    TextView_setText(self->counter, J2C_concat(J2C_concat(Str_valueOfI((int32_t)((self->index + 1))), " / "), Str_valueOfI((int32_t)(J2CList_size(self->stages)))));
    View_setVisibility(self->noPreview, ((s->image == NULL) ? 0 : 8));
    for (int32_t i = 0; (i < ViewGroup_getChildCount(self->dots)); (i++)) {
        {
        View_setBackground(ViewGroup_getChildAt(self->dots, i), MenuKit_shape(((i == self->index) ? MenuKit_ACCENT : 0x66FFFFFF), MenuKit_dp(self->ctx, 4)));
        }
    }
    int32_t mine = (++self->token);
    File * img = Carousel_imageOf(self, self->index);
    if ((img == NULL)) {
        {
        Backdrop_show(self->backdrop, Carousel_fallbackDrawable(self), animate);
        }
    } else {
        {
        ImageLoader_load(self->loader, img, Carousel_anon8_new(self, animate, mine));
        }
    }
    int32_t n = J2CList_size(self->stages);
    if ((n > 1)) {
        {
        ImageLoader_prefetch(self->loader, Carousel_imageOf(self, ((self->index + 1) % n)));
        ImageLoader_prefetch(self->loader, Carousel_imageOf(self, (((self->index - 1) + n) % n)));
        }
    }
}
