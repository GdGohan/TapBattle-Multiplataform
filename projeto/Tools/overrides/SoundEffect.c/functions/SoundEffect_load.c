int32_t SoundEffect_load(SoundEffect *self, Context *context, const char *str) {
    /* Java: i = Integer.parseInt(str.substring(3)); SoundPool.load(asset "<str>.ogg", senao "_0" -> "_"); soundPoolMap[i] = id. */
    if (!self || !context || !str || Str_len(str) < 4) return -1;
    char *end = NULL; long v = strtol(str + 3, &end, 10);
    if (end == str + 3 || (end && *end)) return -1;
    int32_t i = (int32_t)v;
    if (self->soundPool == NULL) self->soundPool = SoundPool_newCompat(20, 3, 80);
    if (self->soundPoolMap == NULL) self->soundPoolMap = J2CMap_new();
    if (!self->soundPool || !self->soundPoolMap) return -1;
    char name[256], alt[256]; snprintf(name, sizeof name, "%s.ogg", str); snprintf(alt, sizeof alt, "%s", str);
    char *us0 = strstr(alt, "_0"); if (us0) memmove(us0 + 1, us0 + 2, strlen(us0 + 2) + 1);   /* replaceFirst("_0", "_") */
    size_t al = strlen(alt); snprintf(alt + al, sizeof alt - al, ".ogg");
    int sid = 0;
    AssetFileDescriptor *fd = AssetManager_openFd(Context_getAssets(context), name, NULL);
    if (!fd && us0) fd = AssetManager_openFd(Context_getAssets(context), alt, NULL);
    if (fd) { sid = SoundPool_loadFd(self->soundPool, fd, 1); AssetFileDescriptor_close(fd); free(fd); }
    if (sid <= 0) {
        const char *path = File_getAbsolutePath(AndroidData_getFile(context, name));
        if (path && File_exists(AndroidData_getFile(context, name))) sid = SoundPool_load(self->soundPool, path, 1);
    }
    if (sid <= 0) return -1;     /* Java devolve -1 sem log (o jogo tenta ids ate 79, a maioria nao existe) */
    J2CMap_putK(self->soundPoolMap, J2C_box(i), J2C_box(sid), J2C_K_INT);   /* chave por valor: playSE consulta com &(int32_t){i} */
    self->sound_count++;
    return i;
}
