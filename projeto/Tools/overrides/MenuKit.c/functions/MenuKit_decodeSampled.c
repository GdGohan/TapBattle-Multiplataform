Bitmap * MenuKit_decodeSampled(File * f, int32_t reqW, int32_t reqH) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    BitmapFactory_Options * o = Options_new();
    (o->inJustDecodeBounds = true);
    BitmapFactory_decodeFile(File_getAbsolutePath(f), o);
    int32_t sample = 1;
    while ((((o->outWidth / (sample * 2)) >= reqW) && ((o->outHeight / (sample * 2)) >= reqH))) {
        (sample *= 2);
    }
    (o->inJustDecodeBounds = false);
    (o->inSampleSize = sample);
    return BitmapFactory_decodeFile(File_getAbsolutePath(f), o);
}
