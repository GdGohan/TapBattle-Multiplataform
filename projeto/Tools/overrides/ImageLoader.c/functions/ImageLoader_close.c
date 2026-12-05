void ImageLoader_close(ImageLoader *self) {
    self->closed = true;
    if (il_cur) { Bitmap_recycle(il_cur); il_cur = NULL; }
}
