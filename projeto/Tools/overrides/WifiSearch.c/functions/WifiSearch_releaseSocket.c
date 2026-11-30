void WifiSearch_releaseSocket(WifiSearch *self) {
    if ((self->server != NULL)) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        NetworkServerThread_cancel(self->server, true);
        J2C_TODO("try/catch não traduzido", "Throwable");
        (self->server = NULL);
        }
    }
    if ((self->client != NULL)) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        NetworkClientThread_cancel(self->client, true);
        J2C_TODO("try/catch não traduzido", "Throwable");
        (self->client = NULL);
        }
    }
}
