/* Mod primeiro; em layout raiz Dump + assets, usa assets como fallback. Config herda da base quando não há override. */
File * ModLoader_redirect(const char * filename, File * base) {
    File * d = ModLoader_dir;
    if ((d == NULL) || (filename == NULL)) return base;
    const char * n = Str_replace(filename, "\\", "/");
    while (Str_startsWith(n, "/")) n = Str_sub(n, 1);
    if (Str_eq(n, "Mods") || Str_startsWith(n, "Mods/")) return base;
    if (Str_len(n) == 0) return File_new(File_getPath(d));

    File * m = File_new2(d, n);
    if (File_exists(m)) return m;
    File * a = File_new2(d, "assets");
    if (File_isDirectory(a)) {
        File * assetFile = File_new2(a, n);
        if (File_exists(assetFile)) return assetFile;
    }
    if (Str_eq(n, "Config") || Str_startsWith(n, "Config/")) {
        return File_exists(base) ? base : m;
    }
    if (!File_exists(base)) return m;
    return base;
}
