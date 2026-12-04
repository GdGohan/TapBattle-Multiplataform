ConnectionManajer *ConnectionManajer_new(void) {
    ConnectionManajer *self = (ConnectionManajer *)J2C_OBJECT_CALLOC(1, sizeof(ConnectionManajer));
    if (!self) return NULL;
    self->__cls = ConnectionManajer_CLSID;
    self->btSocket = NULL;
    self->in = NULL;
    self->out = NULL;
    self->bWrite = false;
    self->bWriteBuf = NULL;
    self->bWriteData = NULL;
    self->bReadData = J2C_NEWARR(int8_t, 4096);
    self->iBufferPos = 0;
    self->bServer = false;
    self->bCanceled = false;
    self->bSendOK = false;
    self->bReadOK = false;
    self->iBusyCount = 0;
    self->bConnect = true;
    self->bResdStop = false;
    self->bout = NULL;
    self->btSocket2 = NULL;
    self->worker = NULL;
    ConnectionManajer___init(self);
    return self;
}
