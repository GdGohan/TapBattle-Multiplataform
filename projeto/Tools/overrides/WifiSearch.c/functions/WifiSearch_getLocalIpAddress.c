void WifiSearch_getLocalIpAddress(WifiSearch *self, OnIPSelectedListener * listener) {
    char ip[64] = "";
    InetAddress * addr = NULL;
    if (ap_net_local_ip(ip, sizeof ip)) {
        addr = InetAddress_getByName(ip);
        if (!WifiSearch_isPrivateIP(self, addr)) { addr = NULL; }     /* so redes locais (10.x, 172.x, 192.168.x), como no original */
    }
    if (addr == NULL) {
        Toast_show(Toast_makeText(NULL, "No local network found. Connect to Wi-Fi/LAN.", 1));
        WifiSearch_killBluetooth__0(self);
        return;
    }
    (self->myip = addr);
    j2c_virt_onIPSelected_1((void *)(listener), addr);
}
