/* j2c v4: TRule (de CharT.java) */
#ifndef J2C_TRULE_H
#define J2C_TRULE_H

typedef struct TRule {
    int32_t __cls;
    int32_t achar;
    int32_t tchar;
    int32_t life;
    int32_t synchro;
    const char * asub;
    const char * sub;
    float speed;
    int32_t afterAno;
    bool dec;
} TRule;


void TRule___init(TRule *self);
TRule *TRule_new(void);
#endif
