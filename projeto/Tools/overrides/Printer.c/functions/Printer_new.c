Printer * Printer_new(OutputStream * os) {
    Printer * self = (Printer *)J2C_OBJECT_CALLOC(1, sizeof(Printer));
    if (self == NULL) return NULL;
    self->__cls = Printer_CLSID;
    self->buf = J2CSB_new();
    self->vars = Vars_new__0();
    self->indentLevel = 0;
    self->padArg = NULL;
    Printer___init(self, os);
    return self;
}
