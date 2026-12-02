/* net_util.c - rede para o multiplayer TCP (todas as plataformas menos PSP, que usa platform_net_psp.c):
 *  ap_net_init()      inicializa a pilha de sockets quando o SDK exige (Windows, 3DS, Switch, Vita, Wii U, Dreamcast)
 *  ap_net_local_ip()  IP local usado para o jogo mostrar "Your device IP" (trick UDP: connect nao envia nada, so escolhe a rota)
 * No PSP o IP vem de sceNetApctlGetInfo. Plataformas sem pilha (PS2 sem IRX de rede) devolvem false e o jogo mostra o erro. */
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
/* Sem android_psp.h de proposito: os SDKs (libctru, libnx...) declaram `Thread` e outros nomes que colidem com a camada Android. */
#include <stddef.h>
#include <stdint.h>
bool ap_net_init(void);
bool ap_net_local_ip(char *out, size_t n);

#if defined(__PSP__)
#include <pspnet.h>
#include <pspnet_apctl.h>
#include <pspkernel.h>
bool ap_net_init(void) { return true; }                      /* sceNetInit/sceNetInetInit estao em platform_net_psp.c */
/* Conecta ao primeiro perfil Wi-Fi salvo (Configuracoes de rede do XMB) se ainda nao houver IP; espera ate ~12 s. */
bool ap_net_local_ip(char *out, size_t n) {
  static bool inited;
  if (!inited) { if (sceNetApctlInit(0x1600, 42) < 0) return false; inited = true; }
  int state = 0; sceNetApctlGetState(&state);
  if (state == 0) sceNetApctlConnect(1);
  for (int i = 0; i < 120 && state != PSP_NET_APCTL_STATE_GOT_IP; i++) { sceKernelDelayThread(100 * 1000); sceNetApctlGetState(&state); }
  if (state != PSP_NET_APCTL_STATE_GOT_IP) return false;
  union SceNetApctlInfo info; memset(&info, 0, sizeof info);
  if (sceNetApctlGetInfo(PSP_NET_APCTL_INFO_IP, &info) < 0 || !info.ip[0]) return false;
  snprintf(out, n, "%s", info.ip); return true;
}
#else
#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif
#if defined(__3DS__) || defined(_3DS)
#include <3ds.h>
#include <malloc.h>
#elif defined(__SWITCH__)
#include <switch.h>
#elif defined(__vita__)
#include <psp2/net/net.h>
#include <psp2/net/netctl.h>
#include <psp2/sysmodule.h>
#elif defined(__dreamcast__) || defined(__DREAMCAST__) || defined(_arch_dreamcast)
#include <kos/net.h>
#endif

bool ap_net_init(void) {
  static int done = 0;
  if (done) return done > 0;
  done = 1;
#if defined(_WIN32)
  WSADATA w; if (WSAStartup(MAKEWORD(2, 2), &w) != 0) { done = -1; return false; }
#elif defined(__3DS__) || defined(_3DS)
  u32 *buf = (u32 *)memalign(0x1000, 0x100000);
  if (!buf || socInit(buf, 0x100000) != 0) { done = -1; return false; }
#elif defined(__SWITCH__)
  if (R_FAILED(socketInitializeDefault())) { done = -1; return false; }
#elif defined(__vita__)
  sceSysmoduleLoadModule(SCE_SYSMODULE_NET);
  static char netmem[1024 * 1024]; SceNetInitParam p = { netmem, sizeof netmem, 0 };
  if (sceNetInit(&p) < 0) { done = -1; return false; }
  sceNetCtlInit();
#elif defined(__dreamcast__) || defined(__DREAMCAST__) || defined(_arch_dreamcast)
  if (net_init(0) < 0) { done = -1; return false; }
#endif
  return true;
}

bool ap_net_local_ip(char *out, size_t n) {
  if (!ap_net_init()) return false;
  /* alvos publicos e de LAN: UDP connect so escolhe a interface de saida (nenhum pacote e enviado) */
  static const char *const probe[] = { "8.8.8.8", "192.168.1.1", "192.168.0.1", "10.0.0.1", "172.16.0.1" };
  for (size_t i = 0; i < sizeof probe / sizeof *probe; i++) {
    int fd = (int)socket(AF_INET, SOCK_DGRAM, 0); if (fd < 0) continue;
    struct sockaddr_in dst; memset(&dst, 0, sizeof dst); dst.sin_family = AF_INET; dst.sin_port = htons(53); dst.sin_addr.s_addr = inet_addr(probe[i]);
    bool ok = false;
    if (connect(fd, (struct sockaddr *)&dst, sizeof dst) == 0) {
      struct sockaddr_in me; socklen_t len = sizeof me; memset(&me, 0, sizeof me);
      if (getsockname(fd, (struct sockaddr *)&me, &len) == 0 && me.sin_addr.s_addr != 0 && (ntohl(me.sin_addr.s_addr) >> 24) != 127) {
        snprintf(out, n, "%s", inet_ntoa(me.sin_addr)); ok = true;
      }
    }
#if defined(_WIN32)
    closesocket(fd);
#else
    close(fd);
#endif
    if (ok) return true;
  }
  return false;
}
#endif
