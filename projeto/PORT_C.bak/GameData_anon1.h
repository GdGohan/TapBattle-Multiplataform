/* j2c v4: GameData_anon1 (de GameData.java) */
#ifndef J2C_GAMEDATA_ANON1_H
#define J2C_GAMEDATA_ANON1_H

typedef struct GameData_anon1 {
    int32_t __cls;
    GameData *j2c_outer;
} GameData_anon1;


void GameData_anon1___init(GameData_anon1 *self);
GameData_anon1 *GameData_anon1_new(GameData *j2c_outer);
int32_t GameData_anon1_compare(GameData_anon1 *self, File * a, File * b);
#endif
