void PacSpriteReader_parseTable(int8_t * src, PacData * d) {
    int32_t count = ((src[0] & 0xFF) | ((src[1] & 0xFF) << 8));
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t tp = ((i << 4) + 2);
        if (((tp + 11) >= J2C_ALEN(src))) {
            break;
        }
        int32_t rel = ((((src[tp] & 0xFF) | ((src[(tp + 1)] & 0xFF) << 8)) | ((src[(tp + 2)] & 0xFF) << 16)) | ((src[(tp + 3)] & 0xFF) << 24));
        int32_t size = ((((src[(tp + 4)] & 0xFF) | ((src[(tp + 5)] & 0xFF) << 8)) | ((src[(tp + 6)] & 0xFF) << 16)) | ((src[(tp + 7)] & 0xFF) << 24));
        int32_t tag = (tp + 8);
        int32_t pos = (((count << 4) + 2) + rel);
        if ((((pos < 0) || (size < 0)) || ((pos + size) > J2C_ALEN(src)))) {
            continue;
        }
        bool png = (((src[tag] == 112) && (src[(tag + 1)] == 110)) && (src[(tag + 2)] == 103));
        if ((png || FormatDetector_isTexture__2(src, pos, size))) {
            {
            J2CList_add(d->images, (void *)(PacSpriteReader_decode(src, pos, size)));
            }
        } else if ((((src[tag] == 99) && (src[(tag + 1)] == 110)) && (src[(tag + 2)] == 118))) {
            {
            (d->cnv = (int8_t *)J2C_arrcopyRange(src, pos, (pos + size), sizeof(int8_t)));
            }
        } else if ((((src[tag] == 100) && (src[(tag + 1)] == 97)) && (src[(tag + 2)] == 99))) {
            {
            (d->dac = (int8_t *)J2C_arrcopyRange(src, pos, (pos + size), sizeof(int8_t)));
            }
        }
        }
    }
}
