/* j2c v4: StickCfg (de Utility.java) */
#ifndef J2C_STICKCFG_H
#define J2C_STICKCFG_H

typedef struct StickCfg {
    int32_t __cls;
    int32_t cx;
    int32_t cy;
    int32_t radius;
    int32_t id;
    float deadzone;
} StickCfg;


void StickCfg___init(StickCfg *self);
StickCfg *StickCfg_new(void);
#endif
