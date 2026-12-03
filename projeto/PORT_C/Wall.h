/* j2c v4: Wall (de StageLimit.java) */
#ifndef J2C_WALL_H
#define J2C_WALL_H

typedef struct Wall {
    int32_t __cls;
    int32_t back;
    int32_t side;
    int32_t hp;
    int32_t dmg;
    int32_t edge;
    int32_t tile;
    int32_t step;
    int32_t max;
    int32_t se;
    int32_t limit;
    int32_t curHp;
    int32_t breaks;
} Wall;


void Wall___init(Wall *self);
Wall *Wall_new(void);
#endif
