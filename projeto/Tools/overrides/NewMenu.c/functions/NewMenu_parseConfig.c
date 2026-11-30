void NewMenu_parseConfig(File * f) {
    bool u = false;
    bool p = false;
    bool sm = false;
    bool bh = false;
    const char * lay = "select.ini";
    const char * bs = "base.png";
    const char * sel = "selected.png";
    const char * el = "";
    int32_t ax = INT32_MIN;
    int32_t ay = INT32_MIN;
    int32_t pad = 0;
    J2CList * lines = Utility_cachedLines(NewMenu_CONFIG);
    if ((lines != NULL)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
            const char * raw = (const char *)J2CList_get(lines, j2c_iNone);
            {
            const char * line = NewMenu_clean(raw);
            if ((Str_len(line) == 0)) {
                continue;
            }
            int32_t sep = Str_indexOfC(line, '=');
            int32_t sep2 = Str_indexOfC(line, ':');
            if (((sep < 0) || ((sep2 >= 0) && (sep2 < sep)))) {
                (sep = sep2);
            }
            if ((sep < 0)) {
                continue;
            }
            const char * k = Str_toLower(Str_trim(Str_sub2(line, 0, sep)));
            const char * v = Str_split(Str_trim(Str_sub(line, (sep + 1))), ";")[0];
            /* J2C_REVIEW: try/catch aproximado */
            if (Str_eq(k, "usemenu")) {
                (u = Str_eqIC(v, "true"));
            } else if (Str_eq(k, "persistentmenu")) {
                (p = Str_eqIC(v, "true"));
            } else if (Str_eq(k, "smooth")) {
                (sm = Str_eqIC(v, "true"));
            } else if ((Str_eq(k, "layout") && (Str_len(v) > 0))) {
                (lay = v);
            } else if ((Str_eq(k, "base") && (Str_len(v) > 0))) {
                (bs = v);
            } else if ((Str_eq(k, "selected") && (Str_len(v) > 0))) {
                {
                (sel = Str_trim(Str_split(v, "\\|")[0]));
                (bh = Str_contains(Str_toLower(v), "|behind"));
                }
            } else if ((Str_eq(k, "elements") && (Str_len(v) > 0))) {
                (el = v);
            } else if (Str_eq(k, "areax")) {
                (ax = ((int32_t)(strtol((const char *)(v), NULL, (int)(10)))));
            } else if (Str_eq(k, "areay")) {
                (ay = ((int32_t)(strtol((const char *)(v), NULL, (int)(10)))));
            } else if (Str_eq(k, "padding")) {
                (pad = fmax(0, ((int32_t)(strtol((const char *)(v), NULL, (int)(10))))));
            }
            J2C_TODO("try/catch não traduzido", "Throwable");
            }
        }
        }
    }
    bool changedImages = (((!Str_eq(bs, NewMenu_baseName)) || (!Str_eq(sel, NewMenu_selectedName))) || (sm != NewMenu_smooth));
    (NewMenu_useMenu = u);
    (NewMenu_persistent = p);
    (NewMenu_smooth = sm);
    (NewMenu_behindSel = bh);
    (NewMenu_elementsName = el);
    (NewMenu_layoutName = lay);
    (NewMenu_baseName = bs);
    (NewMenu_selectedName = sel);
    (NewMenu_areaX = ax);
    (NewMenu_areaY = ay);
    (NewMenu_padding = pad);
    if (changedImages) {
        (NewMenu_texturesDirty = true);
    }
}
