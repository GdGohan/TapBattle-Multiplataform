/* j2c v4: RazData (de MptInstance.java) */
#ifndef J2C_RAZDATA_H
#define J2C_RAZDATA_H

typedef struct RazData {
    int32_t __cls;
    bool used;
    int32_t rot;
    int32_t alpha;
    int32_t xzoom;
    int32_t yzoom;
} RazData;


void RazData___init(RazData *self);
RazData *RazData_new(void);
#endif
