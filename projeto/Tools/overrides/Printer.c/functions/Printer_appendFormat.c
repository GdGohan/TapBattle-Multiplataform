static void Printer_appendFormat(Printer * self, const char * fmt) {
    if (self == NULL || self->buf == NULL || fmt == NULL) return;
    int32_t arg = 0;
    for (int32_t i = 0; fmt[i] != 0;) {
        if (fmt[i] != '%' || fmt[i + 1] == 0) {
            J2CSB_appendC(self->buf, (uint8_t)fmt[i++]);
            continue;
        }
        char spec = fmt[i + 1];
        if (spec == '%') {
            J2CSB_appendC(self->buf, '%');
            i += 2;
            continue;
        }
        if (spec == 'd' || spec == 's') {
            void * value = (self->vars != NULL && arg < self->vars->pos) ? self->vars->values[arg] : NULL;
            arg++;
            if (spec == 'd') {
                J2CSB_appendI(self->buf, J2C_unbox_i(value));
            } else {
                J2CSB_append(self->buf, value != NULL ? (const char *)value : "null");
            }
            i += 2;
            continue;
        }
        J2CSB_appendC(self->buf, '%');
        J2CSB_appendC(self->buf, (uint8_t)spec);
        i += 2;
    }
}
