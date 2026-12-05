void Gate_end(Gate *self) {
    self->busy = false;
    if (gate_waiting) { gate_waiting = false; ExtraModes_pauseGame = false; }
}
