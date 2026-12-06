static void cm_worker(void *p);   /* definida mais abaixo (Tools/patch_psp_network.py); o override pode vir antes */
void ConnectionManajer_setSocket2(ConnectionManajer *self, Socket * socket, bool isServer) {
    (self->btSocket2 = socket);
    (self->bServer = isServer);
    /* J2C_REVIEW: try/catch aproximado */
    (self->in = Socket_getInputStream(self->btSocket2));
    (self->out = Socket_getOutputStream(self->btSocket2));
    self->bConnect = self->in != NULL && self->out != NULL;
    if (self->bConnect) ConnectionManajer_trocarListas(self);
    if (self->worker == NULL) { self->worker = Thread_new(cm_worker, self); Thread_start(self->worker); }
}
