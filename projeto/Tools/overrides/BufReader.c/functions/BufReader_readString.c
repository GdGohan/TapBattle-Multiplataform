const char * BufReader_readString(BufReader *self, int32_t len, const char * enc) {
    /* J2C_REVIEW: try/catch aproximado */
    if ((len > (self->count - self->pos))) {
        (len = (self->count - self->pos));
    }
    const char * s = Str_fromBytesRange(self->buf, self->pos, len);
    (self->pos += len);
    return s;
    J2C_TODO("try/catch não traduzido", "Throwable");
}
