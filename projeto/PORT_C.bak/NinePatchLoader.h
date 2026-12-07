/* j2c v4: NinePatchLoader (de NinePatchLoader.java) */
#ifndef J2C_NINEPATCHLOADER_H
#define J2C_NINEPATCHLOADER_H

typedef struct NinePatchLoader {
    int32_t __cls;
} NinePatchLoader;


void NinePatchLoader___init(NinePatchLoader *self);
NinePatchLoader *NinePatchLoader_new(void);
NinePatchDrawable * NinePatchLoader_load(Context * ctx, int32_t rawResId);
NinePatchDrawable * NinePatchLoader_loadFromFile(Context * ctx, File * file);
int8_t * NinePatchLoader_readAll(Context * ctx, int32_t resId);
int8_t * NinePatchLoader_findChunk(int8_t * png);
int32_t NinePatchLoader_indexOf(int8_t * data, int8_t * pattern);
int32_t NinePatchLoader_readInt(int8_t * data, int32_t off);
#endif
