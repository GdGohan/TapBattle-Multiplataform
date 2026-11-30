/* j2c v4: Link (de AnoInstance.java) */
#ifndef J2C_LINK_H
#define J2C_LINK_H

typedef struct Link {
    int32_t __cls;
    int32_t bx;
    int32_t by;
    int32_t spawnPos;
    int32_t xy;
    int32_t mpt;
    int32_t ano12;
} Link;


void Link___init(Link *self);
Link *Link_new(void);
int32_t Link_flag4(Link *self);
#endif
