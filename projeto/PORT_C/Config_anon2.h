/* j2c v4: Config_anon2 (de Config.java) */
#ifndef J2C_CONFIG_ANON2_H
#define J2C_CONFIG_ANON2_H

typedef struct Config_anon2 {
    int32_t __cls;
    Config *j2c_outer;
} Config_anon2;


void Config_anon2___init(Config_anon2 *self);
Config_anon2 *Config_anon2_new(Config *j2c_outer);
void Config_anon2_onClick(Config_anon2 *self, View * v);
#endif
