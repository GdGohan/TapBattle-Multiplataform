void NewMenu_parseLayout(File * f) {
    int32_t w = 470;
    int32_t h = 240;
    J2CList * list = J2CList_new();
    if (File_exists(f)) {
        {
        J2CList * lines = Utility_cachedLines(J2C_concat(NewMenu_selectDir(), NewMenu_layoutName));
        if ((lines != NULL)) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
                const char * raw = (const char *)J2CList_get(lines, j2c_iNone);
                {
                const char * line = NewMenu_clean(raw);
                if (((Str_len(line) == 0) || Str_startsWith(line, "["))) {
                    continue;
                }
                int32_t eq = Str_indexOfC(line, '=');
                if ((eq < 0)) {
                    continue;
                }
                const char * k = Str_toLower(Str_trim(Str_sub2(line, 0, eq)));
                const char * v = Str_trim(Str_sub(line, (eq + 1)));
                /* J2C_REVIEW: try/catch aproximado */
                if (Str_eq(k, "width")) {
                    (w = ((int32_t)(strtol((const char *)(v), NULL, (int)(10)))));
                } else if (Str_eq(k, "height")) {
                    (h = ((int32_t)(strtol((const char *)(v), NULL, (int)(10)))));
                } else if (Str_eq(k, "slot")) {
                    {
                    const char * * p = Str_split(v, ",");
                    if ((J2C_ALEN(p) >= 4)) {
                        {
                        int32_t * r = J2C_NEWARR(int32_t, 4);
                        for (int32_t i = 0; (i < 4); (i++)) {
                            (r[i] = ((int32_t)(strtol((const char *)(Str_trim(p[i])), NULL, (int)(10)))));
                        }
                        if (((r[2] > 0) && (r[3] > 0))) {
                            J2CList_add(list, (void *)(r));
                        }
                        }
                    }
                    }
                }
                J2C_TODO("try/catch não traduzido", "Throwable");
                }
            }
            }
        }
        }
    }
    if ((J2CList_size(list) == 0)) {
        {
        (w = 470);
        (h = 240);
        int32_t cols = 5;
        int32_t rows = 2;
        int32_t cw = (w / cols);
        int32_t ch = (h / rows);
        int32_t size = 50;
        for (int32_t r = 0; (r < rows); (r++)) {
            for (int32_t c = 0; (c < cols); (c++)) {
                J2CList_add(list, (void *)(J2C_ARRLIT(int32_t, 4, ((c * cw) + ((cw - size) / 2)), ((r * ch) + ((ch - size) / 2)), size, size)));
            }
        }
        }
    }
    (NewMenu_layoutW = w);
    (NewMenu_layoutH = h);
    (NewMenu_slots = (int32_t * *)J2CList_toArray(list));
}
