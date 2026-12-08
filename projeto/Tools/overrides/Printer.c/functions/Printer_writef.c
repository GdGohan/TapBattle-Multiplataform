Printer * Printer_writef(Printer * self, const char * fmt) {
    Printer_appendFormat(self, fmt);
    return self;
}
