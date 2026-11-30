void NewMenu_parseElements(const char * rel) {
    J2CList * list = J2CList_new();
    int32_t * hide = J2C_NEWARR(int32_t, 0);
    bool dp = true;
    bool db = true;
    bool hc = true;
    bool scan = false;
    bool fbDark = false;
    bool keepBase = false;
    const char * bgFile = "";
    const char * bgDir = "";
    J2CList * lines = Utility_cachedLines(rel);
    if ((lines != NULL)) {
        {
        Elem * cur = NULL;
        bool inOpt = false;
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
            const char * raw = (const char *)J2CList_get(lines, j2c_iNone);
            {
            const char * line = NewMenu_clean(raw);
            if ((Str_len(line) == 0)) {
                continue;
            }
            if ((Str_startsWith(line, "[") && Str_endsWith(line, "]"))) {
                {
                const char * n = Str_trim(Str_sub2(line, 1, (Str_len(line) - 1)));
                if (Str_eqIC(n, "options")) {
                    {
                    (inOpt = true);
                    (cur = NULL);
                    }
                } else {
                    {
                    (inOpt = false);
                    (cur = Elem_new());
                    (cur->name = n);
                    J2CList_add(list, (void *)(cur));
                    }
                }
                continue;
                }
            }
            int32_t eq = Str_indexOfC(line, '=');
            if ((eq < 0)) {
                continue;
            }
            const char * k = Str_toLower(Str_trim(Str_sub2(line, 0, eq)));
            const char * v = Str_trim(Str_sub(line, (eq + 1)));
            if (inOpt) {
                {
                if (Str_eq(k, "hide")) {
                    (hide = NewMenu_parseGroups(v));
                } else if (Str_eq(k, "defaultpads")) {
                    (dp = (!Str_eqIC(v, "false")));
                } else if (Str_eq(k, "defaultback")) {
                    (db = (!Str_eqIC(v, "false")));
                } else if (Str_eq(k, "confirmanim")) {
                    (hc = (!Str_eqIC(v, "show")));
                } else if (Str_eq(k, "scangroups")) {
                    (scan = Str_eqIC(v, "true"));
                } else if (Str_eq(k, "fallback")) {
                    (fbDark = (Str_eqIC(v, "dark") || Str_eqIC(v, "escuro")));
                } else if ((Str_eq(k, "background") || Str_eq(k, "bg"))) {
                    (bgFile = v);
                } else if ((Str_eq(k, "backgrounddir") || Str_eq(k, "bgdir"))) {
                    (bgDir = v);
                } else if ((Str_eq(k, "keepbase") || Str_eq(k, "keepbg"))) {
                    (keepBase = Str_eqIC(v, "true"));
                }
                }
            } else if ((cur != NULL)) {
                {
                NewMenu_applyKey(cur, k, v);
                }
            }
            }
        }
        }
    }
    if (((Str_len(bgFile) > 0) || (Str_len(bgDir) > 0))) {
        {
        J2CList * bg = J2CList_new();
        if ((!keepBase)) {
            {
            Elem * hideBase = Elem_new();
            (hideBase->name = "__bg_hide");
            (hideBase->type = "panel");
            (hideBase->ref = "bg.base");
            (hideBase->pvisible = false);
            J2CList_add(bg, (void *)(hideBase));
            }
        }
        if ((Str_len(bgFile) > 0)) {
            {
            Elem * img = Elem_new();
            (img->name = "__bg_image");
            (img->type = "image");
            (img->file = bgFile);
            (img->x = 0);
            (img->y = 0);
            (img->w = 480);
            (img->h = 320);
            (img->fit = "stretch");
            (img->layer = "back");
            J2CList_add(bg, (void *)(img));
            }
        }
        if ((Str_len(bgDir) > 0)) {
            {
            Elem * per = Elem_new();
            (per->name = "__bg_char");
            (per->type = "portrait");
            (per->dir = bgDir);
            (per->x = 0);
            (per->y = 0);
            (per->w = 480);
            (per->h = 320);
            (per->fit = "cover");
            (per->layer = "back");
            (per->noFallback = true);
            J2CList_add(bg, (void *)(per));
            }
        }
        J2CList_addAll(list, 0);
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        Elem * e = (Elem *)J2CList_get(list, j2c_iNone);
        {
        if (Str_eq(e->type, "button")) {
            {
            if ((Str_eq(e->action, "prev") || Str_eq(e->action, "left"))) {
                (e->action_code = NewMenu_BTN_PREV);
            } else if ((Str_eq(e->action, "next") || Str_eq(e->action, "right"))) {
                (e->action_code = NewMenu_BTN_NEXT);
            } else if ((Str_eq(e->action, "back") || Str_eq(e->action, "exit"))) {
                (e->action_code = NewMenu_BTN_BACK);
            } else if ((Str_eq(e->action, "confirm") || Str_eq(e->action, "ok"))) {
                (e->action_code = NewMenu_BTN_CONFIRM);
            }
            }
        }
        if ((Str_eq(e->type, "portrait") && Str_eq(e->fit, "stretch"))) {
            (e->fit = "contain");
        }
        }
    }
    J2CList * pl = J2CList_new();
    J2CList * ll = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        Elem * e = (Elem *)J2CList_get(list, j2c_iNone);
        {
        if ((!Str_eq(e->type, "panel"))) {
            continue;
        }
        if ((Str_len(e->ref) > 0)) {
            NewMenu_resolveRef(e);
        }
        if ((e->group < 0)) {
            continue;
        }
        if (((e->link >= 0) || (e->lano >= 0))) {
            J2CList_add(ll, (void *)(e));
        } else {
            J2CList_add(pl, (void *)(e));
        }
        }
    }
    (NewMenu_panels = (Elem * *)J2CList_toArray(pl));
    (NewMenu_linkPanels = (Elem * *)J2CList_toArray(ll));
    Elem * * old = NewMenu_elems;
    (NewMenu_elems = (Elem * *)J2CList_toArray(list));
    (NewMenu_hideGroups = hide);
    (NewMenu_optDefaultPads = dp);
    (NewMenu_optDefaultBack = db);
    (NewMenu_optHideOnConfirm = hc);
    (NewMenu_optScanGroups = scan);
    (NewMenu_optFallbackDark = fbDark);
    NewMenu_buildInline(list);
    NewMenu_retire(old);
}
