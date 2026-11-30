void WifiSearch_ServerStart(WifiSearch *self, Context * context, int32_t port) {
    (self->server = NULL);
    (self->server = NetworkServerThread_new(self, context, port));
    NetworkServerThread_execute(self->server);
}
