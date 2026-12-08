/* j2c v4: Gate */
#include "j2c_all.h"
/* O jogo e a interface dividem a mesma thread: a espera precisa continuar desenhando a tela (ap_sleep_hook, ligado por ExtraModes_pauseGame). */
static bool gate_waiting;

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
    self->busy = false;
    if (gate_waiting) { gate_waiting = false; ExtraModes_pauseGame = false; }
}

/* completo: 0 TODO */
bool Gate_isBusy(Gate *self) {
    return self->busy;
}

/* parcial: 1 TODO */
void Gate_await(Gate *self) {
    if (!self->busy) { return; }
    gate_waiting = true;
    ExtraModes_pauseGame = true;
    while (self->busy) { Thread_sleep(16); }
}

