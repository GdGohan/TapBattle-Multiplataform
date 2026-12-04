void NetFile_saveIcon(const char * src, const char * dst, int32_t x, int32_t y, int32_t size) {
    Bitmap *b = BitmapFactory_decodeFile(src, NULL), *c;
    if (b == NULL) return;
    int32_t w = Bitmap_getWidth(b), h = Bitmap_getHeight(b);
    if (x < 0 || x >= w) x = 0;
    if (y < 0 || y >= h) y = 0;
    if (size > w - x) size = w - x;
    if (size > h - y) size = h - y;
    c = size > 0 ? Bitmap_createBitmapSub(b, x, y, size, size) : NULL;
    if (c != NULL) { Bitmap_compressToFile(c, Bitmap_CompressFormat_PNG, 100, dst); if (c != b) Bitmap_recycle(c); }
    Bitmap_recycle(b);
}
