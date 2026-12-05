void ImageLoader_load(ImageLoader *self, File * f, Callback * cb) {
    if (f == NULL || self->closed) { return; }
    Bitmap * b = MenuKit_decodeSampled(f, self->w, self->h);
    if (b == NULL) { return; }
    Bitmap * old = il_cur;
    il_cur = b;
    j2c_virt_onLoaded_2((void *)(cb), f, b);
    if (old) { Bitmap_recycle(old); }
}
