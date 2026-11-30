const char * TCBManajer_decode(int8_t * bytes, Charset * charset) {
    (void)charset;
    return bytes ? J2C_decodeUtf8OrSjis(bytes) : "";
}
