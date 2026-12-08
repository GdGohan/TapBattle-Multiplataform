void NewMenu_resolveRef(Elem * e) {
    int32_t dot = Str_lastIndexOf(e->ref, ".l");
    if (((dot > 0) && ((dot + 2) < Str_len(e->ref)))) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                int32_t n = ((int32_t)(J2C_parseIntRadix((const char *)(Str_sub(e->ref, (dot + 2))), (int32_t)(10))));
                if ((n >= 0)) {
                    {
                    if ((e->link < 0)) {
                        (e->link = n);
                    }
                    (e->ref = J2C_strkeep(Str_sub2(e->ref, 0, dot)));
                    }
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                    void * ignored = j2c_te1;
                    (void)ignored;
                }
            }
        }
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(NewMenu_CATALOG); j2c_iNone++) {
        void * * c = NewMenu_CATALOG[j2c_iNone];
        {
        if ((!Str_eq(((const char *)(c[0])), e->ref))) {
            continue;
        }
        if ((e->group < 0)) {
            (e->group = ((int32_t)((intptr_t)(c[1]))));
        }
        if ((e->actor < 0)) {
            (e->actor = ((int32_t)((intptr_t)(c[2]))));
        }
        if ((e->act < 0)) {
            (e->act = ((int32_t)((intptr_t)(c[3]))));
        }
        if ((e->atx == NewMenu_NONE)) {
            (e->atx = ((int32_t)((intptr_t)(c[4]))));
        }
        return;
        }
    }
}
