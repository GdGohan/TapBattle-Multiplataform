void NewMenu_scanArrows(ObjReq * * tab, int32_t n) {
    (NewMenu_arrowPrev = NULL);
    (NewMenu_arrowNext = NULL);
    (NewMenu_storeRect = NULL);
    if ((((tab == NULL) || (!NewMenu_enabled())) || (!NewMenu_elemVisible()))) {
        return;
    }
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if (((((o == NULL) || (o->parent != NULL)) || (o->acttype != 0)) || (((o->ano != 27) && (o->ano != 29)) && (o->ano != 302)))) {
            continue;
        }
        if ((NewMenu_groupOf(o) != 24576)) {
            continue;
        }
        if (J2CMap_has(NewMenu_hiddenRoots, o)) {
            continue;
        }
        int32_t kind = ((o->ano == 302) ? 2 : ((o->ano == 29) ? 1 : 0));
        if (NewMenu_hideNow) {
            {
            bool hid = false;
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(NewMenu_hideGroups); j2c_iNone++) {
                int32_t g = NewMenu_hideGroups[j2c_iNone];
                if ((g == 24576)) {
                    (hid = true);
                }
            }
            if (hid) {
                continue;
            }
            }
        }
        Elem * p = NewMenu_matchPanel(o, 24576);
        NewMenu_noteArrow(o, ((p != NULL) ? p->pad : 0), kind);
        }
    }
}
