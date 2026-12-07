/* j2c v4: PreBattle_anon1_anon1 (de PreBattle.java) */
#ifndef J2C_PREBATTLE_ANON1_ANON1_H
#define J2C_PREBATTLE_ANON1_ANON1_H

typedef struct PreBattle_anon1_anon1 {
    int32_t __cls;
    PreBattle_anon1 *j2c_outer;
} PreBattle_anon1_anon1;


void PreBattle_anon1_anon1___init(PreBattle_anon1_anon1 *self);
PreBattle_anon1_anon1 *PreBattle_anon1_anon1_new(PreBattle_anon1 *j2c_outer);
void PreBattle_anon1_anon1_onChosen(PreBattle_anon1_anon1 *self, const char * f);
void PreBattle_anon1_anon1_onCancel(PreBattle_anon1_anon1 *self);
void PreBattle_anon1_anon1_onClosed(PreBattle_anon1_anon1 *self);
#endif
