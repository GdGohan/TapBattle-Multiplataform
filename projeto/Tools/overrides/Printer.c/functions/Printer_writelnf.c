void Printer_writelnf(Printer * self, const char * fmt) {
    Printer_appendFormat(self, fmt);
    Printer_println__0(self);
}
