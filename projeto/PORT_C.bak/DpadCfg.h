/* j2c v4: DpadCfg (de Utility.java) */
#ifndef J2C_DPADCFG_H
#define J2C_DPADCFG_H

typedef struct DpadCfg {
    int32_t __cls;
    int32_t upX;
    int32_t upY;
    int32_t downX;
    int32_t downY;
    int32_t leftX;
    int32_t leftY;
    int32_t rightX;
    int32_t rightY;
    int32_t ldownX;
    int32_t ldownY;
    int32_t rdownX;
    int32_t rdownY;
    int32_t lupX;
    int32_t lupY;
    int32_t rupX;
    int32_t rupY;
    int32_t id;
} DpadCfg;


void DpadCfg___init(DpadCfg *self);
DpadCfg *DpadCfg_new(void);
#endif
