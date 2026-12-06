/* j2c v4: ModLoader_anon2 (de ModLoader.java) */
#ifndef J2C_MODLOADER_ANON2_H
#define J2C_MODLOADER_ANON2_H

typedef struct ModLoader_anon2 {
    int32_t __cls;
    Context * ctx;
    ModEntry * m;
    Runnable * then;
} ModLoader_anon2;


void ModLoader_anon2___init(ModLoader_anon2 *self);
ModLoader_anon2 *ModLoader_anon2_new(Context * j2c_cap_ctx, ModEntry * j2c_cap_m, Runnable * j2c_cap_then);
void ModLoader_anon2_run(ModLoader_anon2 *self);
#endif
