/* GIF pelo stb_image: quadros ja compostos, com o tempo de cada um (o Java usava android.graphics.Movie). */
void ImageDecoder_decodeGIF(ImageDecoder *self, int8_t * data, int32_t offset, int32_t length) {
    int32_t loop = ImageDecoder_getGifLoopCount(((offset == 0) && (length == J2C_ALEN(data))) ? data : J2C_arrcopyRange(data, offset, (offset + length), sizeof(*(data))));
    self->plays = ((loop < 0) ? 1 : ((loop == 0) ? 0 : (loop + 1)));
    int w = 0, h = 0, n = 0, comp = 0, * delays = NULL;
    unsigned char * px = stbi_load_gif_from_memory((const unsigned char *)data + offset, length, &delays, &w, &h, &n, &comp, 4);
    for (int i = 0; px && i < n; i++) {
        Bitmap * b = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888);
        if (!b) break;
        const unsigned char * s = px + (size_t)i * w * h * 4;
        for (size_t k = 0, t = (size_t)w * h; k < t; k++, s += 4)
            b->pixels[k] = ((uint32_t)s[3] << 24) | ((uint32_t)s[0] << 16) | ((uint32_t)s[1] << 8) | s[2];
        J2CList_add(self->frames, (void *)(b));
        J2CList_add(self->delays, J2C_box((delays && delays[i] > 0) ? delays[i] : 100));
    }
    stbi_image_free(px); stbi_image_free(delays);
}
