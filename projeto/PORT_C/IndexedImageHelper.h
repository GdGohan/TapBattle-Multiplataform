/* j2c v4: IndexedImageHelper (de IndexedImageHelper.java) */
#ifndef J2C_INDEXEDIMAGEHELPER_H
#define J2C_INDEXEDIMAGEHELPER_H

typedef struct IndexedImageHelper {
    int32_t __cls;
} IndexedImageHelper;


void IndexedImageHelper___init(IndexedImageHelper *self);
IndexedImageHelper *IndexedImageHelper_new(void);
Bitmap * IndexedImageHelper_loadWithPalette(int8_t * imageData, File * paletteDir, int32_t paletteIndex);
Bitmap * IndexedImageHelper_applyShadow(Bitmap * src);
PngIndexData * IndexedImageHelper_parsePngIndexed(int8_t * data);
int32_t IndexedImageHelper_readIntBE(int8_t * b, int32_t off);
IndexData * IndexedImageHelper_createIndex(Bitmap * src, File * paletteDir, int32_t paletteIndex);
void IndexedImageHelper_savePalette(int32_t * palette, File * f, int32_t index);
int32_t * IndexedImageHelper_loadPalette__0(File * dir, int32_t index);
int32_t * IndexedImageHelper_loadPalette__1(File * dir, const char * index);
int32_t * IndexedImageHelper_loadActPalette(File * actFile);
Bitmap * IndexedImageHelper_applyPalette(Bitmap * indexMap, int32_t * palette, int32_t * basePalette);
Bitmap * IndexedImageHelper_applyActPalette(int32_t * indices, int32_t w, int32_t h, int32_t * actPalette);
void IndexedImageHelper_saveActAsText(int32_t * palette, File * txtFile);
int32_t * IndexedImageHelper_loadTextPalette(File * txtFile);
int32_t * IndexedImageHelper_loadPaletteFromPng(File * dir, const char * index, const char * str);
void IndexedImageHelper_savePreview(const char * prefix, Bitmap * bmp, File * paletteDir, int32_t paletteIndex);
int32_t IndexedImageHelper_encodeIndex(int32_t idx);
int32_t IndexedImageHelper_decodeIndex(int32_t pixel);
PaletteConfig * IndexedImageHelper_loadPaletteConfig(File * paletteDir);
#endif
