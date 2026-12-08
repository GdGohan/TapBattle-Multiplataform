void BinBuilder_writeIntLE(ByteArrayOutputStream * os, int32_t v) {
    ByteArrayOutputStream_writeArray(os, J2C_ARRLIT(int8_t, 4, ((int8_t)(v & 0xFF)), ((int8_t)((v >> 8) & 0xFF)), ((int8_t)((v >> 16) & 0xFF)), ((int8_t)((v >> 24) & 0xFF))));
}
