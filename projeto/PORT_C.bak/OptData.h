/* j2c v4: OptData (de MptInstance.java) */
#ifndef J2C_OPTDATA_H
#define J2C_OPTDATA_H

typedef struct OptData {
    int32_t __cls;
    bool used;
    int32_t flag;
    int32_t * data;
} OptData;


void OptData___init(OptData *self);
OptData *OptData_new(void);
#endif
