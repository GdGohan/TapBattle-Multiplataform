void StringTexture_loadFont(StringTexture *self) {
    J2CList * list = NULL;
    Typeface * f = NULL;
    /* J2C_REVIEW: try/catch aproximado */
    int32_t count = Utility_getFonts();
    int32_t mode = Utility_Font__0();
    int64_t stamp = File_lastModified(AndroidData_getFile(Utility_activ, "Config/Font.sav"));
    if (((mode != StringTexture_cacheMode) || (stamp != StringTexture_cacheStamp))) {
        {
        Typeface * nf = NULL;
        J2CList * nl = NULL;
        /* J2C_REVIEW: try/catch aproximado */
        switch (mode) {
        case 1:
            (nf = Typeface_createFromFile(AndroidData_getFile(Utility_activ, Utility_Font__1(0))));
            break;
        case 2:
            (nl = StringTexture_loadBitmapFonts(count, false));
            break;
        case 3:
            (nf = Typeface_create(Typeface_MONOSPACE, Typeface_NORMAL));
            break;
        case 4:
            (nl = StringTexture_loadBitmapFonts(count, true));
            break;
        default:
            break;
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        if (((nl != NULL) && (J2CList_size(nl) == 0))) {
            (nl = NULL);
        }
        (StringTexture_cacheMode = mode);
        (StringTexture_cacheStamp = stamp);
        (StringTexture_cacheFace = nf);
        (StringTexture_cacheList = nl);
        }
    }
    (f = StringTexture_cacheFace);
    (list = StringTexture_cacheList);
    J2C_TODO("try/catch não traduzido", "Throwable");
    (self->face = f);
    if ((list != NULL)) {
        {
        (self->renderer = BitmapTextRenderer_new(self->canvas, list));
        (self->newfont = true);
        }
    } else {
        {
        (self->renderer = NULL);
        (self->newfont = false);
        }
    }
}
