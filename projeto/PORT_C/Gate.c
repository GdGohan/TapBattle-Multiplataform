/* j2c v4: Gate */
#include "j2c_all.h"

void Gate___init(Gate *self) {
    if (!self) return;
}

Gate *Gate_new(void) {
    Gate *self = (Gate *)J2C_OBJECT_CALLOC(1, sizeof(Gate));
    if (!self) return NULL;
    self->__cls = Gate_CLSID;
    Gate___init(self);
    return self;
}

/* completo: 0 TODO */
void Gate_begin(Gate *self) {
    (self->busy = true);
}

/* parcial: 1 TODO */
void Gate_end(Gate *self) {
    (self->busy = false);
    J2C_TODO("metodo desconhecido", "notifyAll");
}

/* completo: 0 TODO */
bool Gate_isBusy(Gate *self) {
    return self->busy;
}

/* parcial: 1 TODO */
void Gate_await(Gate *self) {
    while (self->busy) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        J2C_TODO("metodo desconhecido", "wait");
        }
    }
}

