/* j2c v4: RazData (de MptInstance.java) */
#ifndef J2C_RAZDATA_2_H
#define J2C_RAZDATA_2_H

typedef struct RazData_2 {
    int32_t __cls;
    bool used;
    int32_t rot;
    int32_t alpha;
    int32_t xzoom;
    int32_t yzoom;
} RazData_2;


void RazData_2___init(RazData_2 *self);
RazData_2 *RazData_2_new(void);
#endif
