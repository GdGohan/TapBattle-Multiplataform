void Printer___init(Printer * self, OutputStream * os) {
    if (self == NULL) return;
    self->out = (PrintStream *)(void *)os;
}
