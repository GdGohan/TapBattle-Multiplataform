int32_t ImageDecoder_readShort(int8_t * bytes, int32_t offset) {
    const uint8_t * p = (const uint8_t *)bytes + offset;
    return (p[0] << 8) | p[1];
}
