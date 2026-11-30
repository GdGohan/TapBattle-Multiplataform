/* Incluido com -include ao compilar para Windows (mingw): mkdir de 1 argumento, sem mallinfo, sem colisao de UUID. */
#ifdef _WIN32
#define UUID_DEFINED 1                       /* o jogo tem seu proprio "UUID"; evita o typedef GUID do rpcdce.h */
#define WIN32_LEAN_AND_MEAN 1
#include <io.h>
#include <direct.h>
#define mkdir(p, ...) _mkdir(p)
#define mallinfo() ((struct { size_t uordblks; }){ 0 })
#endif
