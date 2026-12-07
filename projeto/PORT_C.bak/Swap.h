/* j2c v4: Swap (de Swap.java) */
#ifndef J2C_SWAP_H
#define J2C_SWAP_H

typedef struct Swap {
    int32_t __cls;
} Swap;

extern bool Swap_z;
extern bool Swap_check;
extern J2CList * Swap_swapRules;
extern int64_t Swap_swapStamp;

void Swap___init(Swap *self);
Swap *Swap_new(void);
void Swap_onCreate(Swap *self, Bundle * savedInstanceState);
void Swap_refreshRules(Context * ctx);
bool Swap_hasRule(int32_t i, int32_t i2, Context * ctx);
bool Swap_CpuPlayer(int32_t i, int32_t i2, Context * context);
void Swap_initS(void);
int32_t Swap_getMaxPChar(Context * context);
GameData * * Swap_Init(GlobalWork * var1, int32_t var2);
void Swap__clinit(void);
#endif
