void StringTexture__clinit(void) {
    StringTexture_TAG = "StringTexture";
    StringTexture_vf = Typeface_create(Typeface_MONOSPACE, Typeface_NORMAL);
    StringTexture_era = J2C_NEWARR(float, 1024);
    StringTexture_cacheMode = (-1);
    StringTexture_cacheStamp = (-1LL);
    StringTexture_cacheFace = NULL;
    StringTexture_cacheList = NULL;
}
