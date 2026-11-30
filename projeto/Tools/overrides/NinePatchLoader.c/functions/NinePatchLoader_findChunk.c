int8_t * NinePatchLoader_findChunk(int8_t * png) {
    int8_t * npTc = J2C_ARRLIT(int8_t, 4, 'n', 'p', 'T', 'c');
    int32_t idx = NinePatchLoader_indexOf(png, npTc);
    if ((idx < 0)) {
        return NULL;
    }
    int32_t length = NinePatchLoader_readInt(png, (idx - 4));
    int32_t start = (idx + 4);
    int32_t end = (start + length);
    if ((end > J2C_ALEN(png))) {
        return NULL;
    }
    return (int8_t *)J2C_arrcopyRange(png, start, end, sizeof(int8_t));
}
