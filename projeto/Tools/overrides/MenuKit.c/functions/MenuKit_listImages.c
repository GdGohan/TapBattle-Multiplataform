J2CList * MenuKit_listImages(File * dir) {
    J2CList * out = J2CList_new();
    if (((dir == NULL) || (!File_isDirectory(dir)))) {
        return out;
    }
    File * * files = File_listFiles(dir);
    if ((files == NULL)) {
        return out;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
        File * f = files[j2c_iNone];
        {
        if (((File_isFile(f) && MenuKit_isImage(File_getName(f))) && (!Str_eqIC(MenuKit_baseName(File_getName(f)), "default")))) {
            J2CList_add(out, (void *)(f));
        }
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "sort");
    return out;
}
