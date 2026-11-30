/* j2c v4: AssetUtils (de AssetUtils.java) */
#ifndef J2C_ASSETUTILS_H
#define J2C_ASSETUTILS_H

typedef struct AssetUtils {
    int32_t __cls;
} AssetUtils;


void AssetUtils___init(AssetUtils *self);
AssetUtils *AssetUtils_new(void);
const char * AssetUtils_loadFirstLineFromAsset(Context * context, const char * filename);
const char * AssetUtils_getUpdateUrl(Context * context);
#endif
