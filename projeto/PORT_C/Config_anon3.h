/* j2c v4: Config_anon3 (de Config.java) */
#ifndef J2C_CONFIG_ANON3_H
#define J2C_CONFIG_ANON3_H

typedef struct Config_anon3 {
    int32_t __cls;
    Config *j2c_outer;
    LayoutParams * params;
} Config_anon3;


void Config_anon3___init(Config_anon3 *self);
Config_anon3 *Config_anon3_new(Config *j2c_outer, LayoutParams * j2c_cap_params);
bool Config_anon3_onTouch(Config_anon3 *self, View * v, MotionEvent * event);
#endif
