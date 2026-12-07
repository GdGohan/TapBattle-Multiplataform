/* j2c v4: Printer */
#include "j2c_all.h"

void Printer___init(Printer *self, OutputStream * os) {
    if (!self) return;
    if ((os == NULL)) {
        {
        (self->out = J2C_TODO("campo de objeto sem tipo", "out"));
        return;
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->out = J2C_TODO("new de classe externa", "PrintStream"));
}

Printer *Printer_new(OutputStream * os) {
    Printer *self = (Printer *)J2C_OBJECT_CALLOC(1, sizeof(Printer));
    if (!self) return NULL;
    self->__cls = Printer_CLSID;
    self->buf = J2CSB_new();
    self->vars = Vars_new__1(((int8_t)(0)));
    self->indentLevel = 0;
    Printer___init(self, os);
    return self;
}

/* completo: 0 TODO */
void Printer_indent(Printer *self, int32_t delta) {
    if (((self->indentLevel + delta) < 0)) {
        (self->indentLevel = 0);
    } else {
        (self->indentLevel += delta);
    }
}

/* parcial: 2 TODO */
void Printer_println__0(Printer *self) {
    if ((J2CSB_len(self->buf) > 0)) {
        {
        if ((self->indentLevel > 0)) {
            {
            J2C_TODO("metodo de objeto externo", "PrintStream.printf");
            }
        }
        J2C_TODO("metodo de objeto externo", "PrintStream.print");
        J2C_TODO("StringBuilder.delete");
        }
    }
    j2c_virt_println_0((void *)(self->out));
}

/* completo: 0 TODO */
void Printer_println__1(Printer *self, const char * s) {
    J2CSB_append(self->buf, s);
    Printer_println__0(self);
}

/* completo: 0 TODO */
bool Printer_hasPendingLine(Printer *self) {
    return (J2CSB_len(self->buf) > 0);
}

/* parcial: 2 TODO */
Printer * Printer_writef(Printer *self, const char * fmt) {
    J2CSB_append(self->buf, Str_format(J2C_TODO("campo de objeto sem tipo", "US"), fmt, self->vars->values));
    return self;
}

/* parcial: 2 TODO */
void Printer_writelnf(Printer *self, const char * fmt) {
    J2CSB_append(self->buf, Str_format(J2C_TODO("campo de objeto sem tipo", "US"), fmt, self->vars->values));
    Printer_println__0(self);
}

