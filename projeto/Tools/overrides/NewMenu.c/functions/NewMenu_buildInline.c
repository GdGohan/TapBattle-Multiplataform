void NewMenu_buildInline(J2CList * list) {
    J2CList * il = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        Elem * e = (Elem *)J2CList_get(list, j2c_iNone);
        {
        if ((Str_eq(e->type, "panel") || (!e->hasPrio))) {
            continue;
        }
        /* J2C_REVIEW: try/catch aproximado */
        (e->prioKey = ((int32_t)(strtol((const char *)(Str_trim(e->prioRaw)), NULL, (int)(10)))));
        J2C_TODO("try/catch não traduzido", "Throwable");
        if ((!Str_eq(e->type, "ano"))) {
            J2CList_add(il, (void *)(e));
        }
        }
    }
    for (int32_t i = 1; (i < J2CList_size(il)); (i++)) {
        {
        Elem * e = ((Elem *)(J2CList_get(il, i)));
        int32_t j = (i - 1);
        while (((j >= 0) && (((Elem *)(J2CList_get(il, j)))->prioKey > e->prioKey))) {
            {
            J2CList_set(il, (j + 1), (void *)(((Elem *)(J2CList_get(il, j)))));
            (j--);
            }
        }
        J2CList_set(il, (j + 1), (void *)(e));
        }
    }
    (NewMenu_inlineEls = (Elem * *)J2CList_toArray(il));
}
