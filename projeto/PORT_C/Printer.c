/* j2c v4: Printer */
#include "j2c_all.h"

static void Printer_appendFormat(Printer * self, const char * fmt) ;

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

void Printer___init(Printer * self, OutputStream * os) {
    if (self == NULL) return;
    self->out = (PrintStream *)(void *)os;
}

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

/* completo: 0 TODO */
void Printer_indent(Printer *self, int32_t delta) {
    if (((self->indentLevel + delta) < 0)) {
        (self->indentLevel = 0);
    } else {
        (self->indentLevel += delta);
    }
}

/* parcial: 2 TODO */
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
Printer * Printer_writef(Printer * self, const char * fmt) {
    Printer_appendFormat(self, fmt);
    return self;
}

/* parcial: 2 TODO */
void Printer_writelnf(Printer * self, const char * fmt) {
    Printer_appendFormat(self, fmt);
    Printer_println__0(self);
}

