void ImageLoader___init(ImageLoader *self, Context * c) {
    (void)c;
    DisplayMetrics * dm = ap_displayMetrics();
    self->w = J2C_maxI(dm->widthPixels, dm->heightPixels);
    self->h = J2C_minI(dm->widthPixels, dm->heightPixels);
}
