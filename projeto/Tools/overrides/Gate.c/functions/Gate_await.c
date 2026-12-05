void Gate_await(Gate *self) {
    if (!self->busy) { return; }
    gate_waiting = true;
    ExtraModes_pauseGame = true;
    while (self->busy) { Thread_sleep(16); }
}
