bool WifiSearch_isNetworkAvailable(WifiSearch *self) {
    (void)self;
    return true;       /* sem ConnectivityManager: se nao houver rede, getLocalIpAddress avisa (e conexoes por IP manual ainda funcionam em loopback/LAN) */
}
