int32_t ImageDecoder_readInt(int8_t * bytes, int32_t offset) {
    const uint8_t * p = (const uint8_t *)bytes + offset;
    return (int32_t)(((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3]);
}
