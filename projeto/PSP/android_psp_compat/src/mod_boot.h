#ifndef MOD_BOOT_H
#define MOD_BOOT_H
#include <stdbool.h>
#include "android_psp.h"
bool tcb_mod_begin(Context *ctx);
bool tcb_mod_frame(InputDispatcher *in, int w, int h);
#endif
