/* j2c v4: IndexData (de IndexedImageHelper.java) */
#ifndef J2C_INDEXDATA_H
#define J2C_INDEXDATA_H

typedef struct IndexData {
    int32_t __cls;
    Bitmap * indexBitmap;
    int32_t * basePalette;
    int32_t colorCount;
} IndexData;


void IndexData___init(IndexData *self);
IndexData *IndexData_new(void);
#endif
