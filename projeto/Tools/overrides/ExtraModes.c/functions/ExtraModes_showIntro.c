bool ExtraModes_showIntro(void) {
    if (ExtraModes_cfgIntroShown) {
        return false;
    }
    (ExtraModes_cfgIntroShown = true);
    bool use = false;
    bool once = true;
    const char * music = "";
    (ExtraModes_slides = J2CList_new());
    Slide * cur = NULL;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ExtraModes_readLines("Config/Intro.ini")); j2c_iNone++) {
        const char * raw = (const char *)J2CList_get(ExtraModes_readLines("Config/Intro.ini"), j2c_iNone);
        {
        const char * l = Str_trim(raw);
        if (ExtraModes_isComment(l)) {
            continue;
        }
        if (Str_eqIC(l, "[slide]")) {
            {
            (cur = Slide_new());
            J2CList_add(ExtraModes_slides, (void *)(cur));
            continue;
            }
        }
        if ((Str_indexOfC(l, '=') < 0)) {
            continue;
        }
        const char * k = Str_toLower(Str_trim(Str_sub2(l, 0, Str_indexOfC(l, '='))));
        const char * v = Str_trim(Str_sub(l, (Str_indexOfC(l, '=') + 1)));
        if ((cur == NULL)) {
            {
            if (Str_eq(k, "useintro")) {
                (use = Str_eqIC(v, "true"));
            } else if (Str_eq(k, "once")) {
                (once = (!Str_eqIC(v, "false")));
            } else if (Str_eq(k, "music")) {
                (music = v);
            } else if (Str_eq(k, "character")) {
                (ExtraModes_introCharacter = v);
            } else if (Str_eq(k, "name")) {
                (ExtraModes_introName = v);
            } else if (Str_eq(k, "side")) {
                (ExtraModes_introSide = J2C_strkeep(Str_toLower(v)));
            }
            }
        } else {
            {
            if (Str_eq(k, "image")) {
                (cur->image = v);
            } else if (Str_eq(k, "video")) {
                (cur->video = v);
            } else if (Str_eq(k, "text")) {
                (cur->text = Str_replace(v, "\\n", "\n"));
            } else if (Str_eq(k, "time")) {
                (cur->time = ExtraModes_toInt(v, 0));
            } else if (Str_eq(k, "character")) {
                (cur->character = v);
            } else if (Str_eq(k, "name")) {
                (cur->name = v);
            } else if (Str_eq(k, "side")) {
                (cur->side = Str_toLower(v));
            } else if (Str_eq(k, "target")) {
                {
                const char * * p = Str_split(v, ",");
                if ((J2C_ALEN(p) == 4)) {
                    {
                    /* J2C_REVIEW: try/catch aproximado */
                    (cur->target = J2C_ARRLIT(float, 4, ((float)(strtof((const char *)(Str_trim(p[0])), NULL))), ((float)(strtof((const char *)(Str_trim(p[1])), NULL))), ((float)(strtof((const char *)(Str_trim(p[2])), NULL))), ((float)(strtof((const char *)(Str_trim(p[3])), NULL)))));
                    (cur->tap = true);
                    J2C_TODO("try/catch não traduzido", "Throwable");
                    }
                }
                }
            } else if (Str_eq(k, "action")) {
                (cur->tap = Str_eqIC(v, "tap"));
            }
            }
        }
        }
    }
    if ((((!use) || (!ExtraModes_hasUI())) || (J2CList_size(ExtraModes_slides) == 0))) {
        return false;
    }
    if ((once && File_exists(Utility_getFile("Config/Intro.sav")))) {
        return false;
    }
    if (once) {
        ExtraModes_writeText("Config/Intro.sav", "seen\n");
    }
    (ExtraModes_pauseGame = true);
    (ExtraModes_slideIdx = 0);
    const char * bgm = music;
    ExtraModes_ui((Runnable *)ExtraModes_anon15_new(bgm));
    return true;
}
