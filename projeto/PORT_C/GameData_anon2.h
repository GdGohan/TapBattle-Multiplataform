/* j2c v4: GameData_anon2 (de GameData.java) */
#ifndef J2C_GAMEDATA_ANON2_H
#define J2C_GAMEDATA_ANON2_H

typedef struct GameData_anon2 {
    int32_t __cls;
    GameData *j2c_outer;
} GameData_anon2;


void GameData_anon2___init(GameData_anon2 *self);
GameData_anon2 *GameData_anon2_new(GameData *j2c_outer);
int32_t GameData_anon2_compare(GameData_anon2 *self, ZipEntry * a, ZipEntry * b);
#endif
