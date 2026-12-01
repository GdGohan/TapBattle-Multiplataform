/* j2c v4: AssetUtils */
#include "j2c_all.h"

void AssetUtils___init(AssetUtils *self) {
    if (!self) return;
}

AssetUtils *AssetUtils_new(void) {
    AssetUtils *self = (AssetUtils *)J2C_OBJECT_CALLOC(1, sizeof(AssetUtils));
    if (!self) return NULL;
    self->__cls = AssetUtils_CLSID;
    AssetUtils___init(self);
    return self;
}

/* completo: 0 TODO */
const char * AssetUtils_loadFirstLineFromAsset(Context * context, const char * filename) {
    const char * volatile firstLine = NULL;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_new(InputStreamReader_new(AssetManager_openIS(Context_getAssets(context), filename), NULL));
            (firstLine = BufferedReader_readLine(reader));
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * ex = j2c_te1;
                (void)ex;
                J2C_ex_printStackTrace(ex);
            }
        }
    }
    return firstLine;
}

/* completo: 0 TODO */
const char * AssetUtils_getUpdateUrl(Context * context) {
    const char * firstLine = AssetUtils_loadFirstLineFromAsset(context, "update.json");
    return firstLine;
}

