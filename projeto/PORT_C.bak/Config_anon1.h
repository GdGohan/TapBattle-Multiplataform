/* j2c v4: Config_anon1 (de Config.java) */
#ifndef J2C_CONFIG_ANON1_H
#define J2C_CONFIG_ANON1_H

typedef struct Config_anon1 {
    int32_t __cls;
    Config *j2c_outer;
} Config_anon1;


void Config_anon1___init(Config_anon1 *self);
Config_anon1 *Config_anon1_new(Config *j2c_outer);
void Config_anon1_onClick(Config_anon1 *self, View * v);
#endif
