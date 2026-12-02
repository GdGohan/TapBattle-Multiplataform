void WifiSearch_scanNetworkDevices(WifiSearch *self) {
    /* "Automatic" no Android varre a sub-rede com InetAddress.isReachable (ICMP). Aqui vai direto para o IP manual, que funciona em todas as plataformas. */
    WifiSearch_showIpInputDialog(self);
}
