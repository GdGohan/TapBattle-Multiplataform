/* Inicialização PSP da pilha TCP. Mantido separado para que os stubs
 * sceNet/sceNetInet permaneçam contíguos no ELF final. */
#ifdef __PSP__
#include "android_psp.h"
#include "../../PORT_C/include/jdk_shim.h"
#include <pspkernel.h>
#include <pspnet.h>
#include <pspnet_inet.h>

static int g_net_ok;

/* No PPSSPP os sockets nunca bloqueiam: accept/recv/send voltam na hora com EAGAIN (11). O jogo espera o comportamento bloqueante. */
static int again(void) { if (sceNetInetGetErrno() != 11) return 0; sceKernelDelayThread(2000); return 1; }

int j2c_psp_net_socket(int domain, int type, int protocol) {
  return sceNetInetSocket(domain, type, protocol);
}
int j2c_psp_net_connect(int fd, const struct sockaddr *addr, int len) {
  return sceNetInetConnect(fd, addr, len);
}
int j2c_psp_net_bind(int fd, const struct sockaddr *addr, int len) {
  return sceNetInetBind(fd, addr, len);
}
int j2c_psp_net_listen(int fd, int backlog) {
  return sceNetInetListen(fd, backlog);
}
int j2c_psp_net_accept(int fd, struct sockaddr *addr, int *len) {
  int r; do r = sceNetInetAccept(fd, addr, len); while (r < 0 && again()); return r;
}
int j2c_psp_net_close(int fd) {
  return sceNetInetClose(fd);
}
int j2c_psp_net_send(int fd, const void *buf, int len, int flags) {
  int r; do r = sceNetInetSend(fd, buf, len, flags); while (r < 0 && again()); return r;
}
int j2c_psp_net_recv(int fd, void *buf, int len, int flags) {
  int r; do r = sceNetInetRecv(fd, buf, len, flags); while (r < 0 && again()); return r;
}
int j2c_psp_net_setsockopt(int fd, int level, int opt, const void *v, int len) { return sceNetInetSetsockopt(fd, level, opt, v, len); }
/* Bytes prontos para ler, sem esperar (0x2 = PEEK, 0x80 = DONTWAIT). Conexao fechada ou com erro: 1, para o read() devolver o fim. */
int j2c_psp_net_avail(int fd) {
  char peek[1024]; int r = sceNetInetRecv(fd, peek, sizeof peek, 0x82);
  return r > 0 ? r : (r < 0 && sceNetInetGetErrno() == 11) ? 0 : 1;
}
int j2c_psp_net_select(int nfds, fd_set *readfds, fd_set *writefds,
                       fd_set *exceptfds, struct timeval *timeout) {
  return sceNetInetSelect(nfds, readfds, writefds, exceptfds, timeout);
}

bool psp_net_init(void) {
  if (g_net_ok) return true;
  int rc = sceNetInit(128 * 1024, 42, 0x2000, 42, 0x2000);
  if (rc < 0) {
    ap_plat_log(LOG_WARN, "network", "sceNetInit falhou");
    return false;
  }
  rc = sceNetInetInit();
  if (rc < 0) {
    ap_plat_log(LOG_WARN, "network", "sceNetInetInit falhou");
    sceNetTerm();
    return false;
  }
  g_net_ok = 1;
  ap_plat_log(LOG_INFO, "network", "pilha PSP inicializada");
  return true;
}

void psp_net_shutdown(void) {
  if (!g_net_ok) return;
  sceNetInetTerm();
  sceNetTerm();
  g_net_ok = 0;
}
#endif
