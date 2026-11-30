void WifiSearch_ClientStart(WifiSearch *self, Context * context, InetAddress * ipAddress, int32_t port) {
    (self->client = NULL);
    (self->client = NetworkClientThread_new(self, context, ipAddress, port));
    NetworkClientThread_execute(self->client);
}
