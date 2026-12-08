void Printer_println__0(Printer * self) {
    if (self == NULL) return;
    OutputStream * out = (OutputStream *)(void *)self->out;
    if (out == NULL) return;
    int32_t len = J2CSB_len(self->buf);
    if (len > 0) {
        for (int32_t i = 0; i < self->indentLevel; i++) OutputStream_writeByte(out, ' ');
        OutputStream_write(out, (const uint8_t *)J2CSB_str(self->buf), 0, len);
    }
    OutputStream_writeByte(out, '\n');
    OutputStream_flush(out);
    J2CSB_setLen(self->buf, 0);
}
