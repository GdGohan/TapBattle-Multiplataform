Typeface * NewMenu_faceOf(Elem * e) {
    const char * key = J2C_concat(J2C_concat(e->font, "|"), Str_valueOfB((bool)(e->bold)));
    Typeface * f = ((Typeface *)(J2CMap_get(NewMenu_FACES, ((const void *)(key)))));
    if ((f != NULL)) {
        return f;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((Str_len(e->font) > 0)) {
        {
        File * ff = Utility_getFile(J2C_concat(NewMenu_selectDir(), e->font));
        if (File_isFile(ff)) {
            (f = Typeface_createFromFile(ff));
        }
        }
    }
    if ((f == NULL)) {
        (f = (e->bold ? Typeface_DEFAULT_BOLD : Typeface_DEFAULT));
    }
    J2CMap_putK(NewMenu_FACES, ((const void *)((void *)(J2C_strkeep(key)))), (void *)((void *)(f)), J2C_K_STR);
    return f;
}
