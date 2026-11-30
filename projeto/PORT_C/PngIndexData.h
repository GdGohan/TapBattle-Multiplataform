/* j2c v4: PngIndexData (de IndexedImageHelper.java) */
#ifndef J2C_PNGINDEXDATA_H
#define J2C_PNGINDEXDATA_H

typedef struct PngIndexData {
    int32_t __cls;
    int32_t width;
    int32_t height;
    int32_t * palette;
    int32_t * indices;
} PngIndexData;


void PngIndexData___init(PngIndexData *self);
PngIndexData *PngIndexData_new(void);
#endif
