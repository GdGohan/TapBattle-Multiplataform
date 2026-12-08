void Carousel_loadStages(Carousel *self) {
    File * dir = AndroidData_getFile(self->ctx, "Back");
    (self->defaultFile = MenuKit_findImage(dir, "default"));
    J2CList * entries = MenuKit_readEntries(AndroidData_getFile(self->ctx, "Config/BackNo.dac"), "$BACK_");
    J2CList * pool = MenuKit_listImages(dir);
    J2CList * explicit = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(entries); j2c_iNone++) {
        Entry * e = (Entry *)J2CList_get(entries, j2c_iNone);
        {
        if ((Str_len(e->extra) > 0)) {
            J2CList_addUniqueK(explicit, (void *)(J2C_strkeep(Str_toLower(e->extra))), J2C_K_STR);
        }
        }
    }
    for (int32_t i = (J2CList_size(pool) - 1); (i >= 0); (i--)) {
        {
        if (J2CList_containsK(explicit, ((const void *)(Str_toLower(File_getName(((File *)(J2CList_get(pool, i))))))), J2C_K_STR)) {
            J2CList_removeAt(pool, i);
        }
        }
    }
    int32_t j2c_auto = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(entries); j2c_iNone++) {
        Entry * e = (Entry *)J2CList_get(entries, j2c_iNone);
        {
        int32_t volatile id;
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                (id = ((int32_t)(J2C_parseIntRadix((const char *)(e->key), (int32_t)(10)))));
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                    void * ex = j2c_te1;
                    (void)ex;
                    Log_w(MenuStage_TAG, J2C_concat(J2C_concat("BackNo.dac: id inválido '", e->key), "', linha ignorada"));
                    continue;
                }
            }
        }
        File * img = NULL;
        if ((Str_len(e->extra) > 0)) {
            {
            File * f = File_new2(dir, e->extra);
            if ((!File_isFile(f))) {
                (f = MenuKit_findImage(dir, MenuKit_baseName(e->extra)));
            }
            if (((f != NULL) && File_isFile(f))) {
                (img = f);
            }
            }
        } else if ((j2c_auto < J2CList_size(pool))) {
            {
            (img = ((File *)(J2CList_get(pool, j2c_auto))));
            }
        }
        if ((Str_len(e->extra) == 0)) {
            (j2c_auto++);
        }
        J2CList_add(self->stages, (void *)(Stage_new(id, e->label, img)));
        }
    }
    int32_t start = 0;
    for (int32_t i = 0; (i < J2CList_size(self->stages)); (i++)) {
        {
        if ((((Stage *)(J2CList_get(self->stages, i)))->id == TCBManajer_iBackNo)) {
            {
            (start = i);
            break;
            }
        }
        }
    }
    (self->index = start);
}
