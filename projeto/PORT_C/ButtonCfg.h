/* j2c v4: ButtonCfg (de Utility.java) */
#ifndef J2C_BUTTONCFG_H
#define J2C_BUTTONCFG_H

typedef struct ButtonCfg {
    int32_t __cls;
    const char * name;
    int32_t x;
    int32_t y;
    int32_t id;
} ButtonCfg;


void ButtonCfg___init(ButtonCfg *self);
ButtonCfg *ButtonCfg_new(void);
#endif
