/* j2c v4: Rule (de BackDestruction.java) */
#ifndef J2C_RULE_H
#define J2C_RULE_H

typedef struct Rule {
    int32_t __cls;
    int32_t se;
    int32_t back;
    int32_t newBack;
} Rule;


void Rule___init(Rule *self, int32_t se, int32_t back, int32_t newBack);
Rule *Rule_new(int32_t se, int32_t back, int32_t newBack);
#endif
