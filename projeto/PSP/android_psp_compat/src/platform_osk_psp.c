/* Fallback PSP para entrada textual. O OSK do sceUtility fica desativado
 * nesta etapa porque seus stubs interrompem a tabela contígua de imports do
 * PRX; o modo Wi-Fi TCP continua independente deste caminho. */
#ifdef __PSP__
#include "android_psp.h"

bool ap_plat_osk(const char *title, const char *initial, char *out,
                 size_t n, bool numeric) {
  (void)title;
  (void)initial;
  (void)out;
  (void)n;
  (void)numeric;
  return false;
}
#endif
