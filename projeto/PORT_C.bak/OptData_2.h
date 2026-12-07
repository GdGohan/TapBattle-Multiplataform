/* j2c v4: OptData (de MptInstance.java) */
#ifndef J2C_OPTDATA_2_H
#define J2C_OPTDATA_2_H

typedef struct OptData_2 {
    int32_t __cls;
    bool used;
    int32_t flag;
    int32_t * data;
} OptData_2;


void OptData_2___init(OptData_2 *self);
OptData_2 *OptData_2_new(void);
#endif
