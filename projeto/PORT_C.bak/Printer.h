/* j2c v4: Printer (de DacExtractor.java) */
#ifndef J2C_PRINTER_H
#define J2C_PRINTER_H

typedef struct Printer {
    int32_t __cls;
    PrintStream * out;
    J2CSB * buf;
    Vars * vars;
    int32_t indentLevel;
    void * * padArg;
} Printer;


void Printer___init(Printer *self, OutputStream * os);
Printer *Printer_new(OutputStream * os);
void Printer_indent(Printer *self, int32_t delta);
void Printer_println__0(Printer *self);
void Printer_println__1(Printer *self, const char * s);
bool Printer_hasPendingLine(Printer *self);
Printer * Printer_writef(Printer *self, const char * fmt);
void Printer_writelnf(Printer *self, const char * fmt);
#endif
