void ImageDecoder_writeChunk(OutputStream * os, const char * type, int8_t * data) {
    ByteArrayOutputStream * out = (ByteArrayOutputStream *)os;  /* todos os chamadores passam um ByteArrayOutputStream */
    uint8_t n[4], crc[4] = { 0, 0, 0, 0 };                      /* o stb_image nao confere o CRC */
    uint32_t len = (uint32_t)J2C_ALEN(data);
    n[0] = (uint8_t)(len >> 24); n[1] = (uint8_t)(len >> 16); n[2] = (uint8_t)(len >> 8); n[3] = (uint8_t)len;
    ByteArrayOutputStream_write(out, n, 0, 4);
    ByteArrayOutputStream_write(out, (const uint8_t *)type, 0, 4);
    ByteArrayOutputStream_write(out, (const uint8_t *)data, 0, (int32_t)len);
    ByteArrayOutputStream_write(out, crc, 0, 4);
}
