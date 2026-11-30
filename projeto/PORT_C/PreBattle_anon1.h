/* j2c v4: PreBattle_anon1 (de PreBattle.java) */
#ifndef J2C_PREBATTLE_ANON1_H
#define J2C_PREBATTLE_ANON1_H

typedef struct PreBattle_anon1 {
    int32_t __cls;
    Context * ctx;
    Gate * gate;
    float vol;
} PreBattle_anon1;


void PreBattle_anon1___init(PreBattle_anon1 *self);
PreBattle_anon1 *PreBattle_anon1_new(Context * j2c_cap_ctx, Gate * j2c_cap_gate, float j2c_cap_vol);
void PreBattle_anon1_run(PreBattle_anon1 *self);
#endif
