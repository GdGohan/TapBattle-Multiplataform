Elem * NewMenu_matchLink(ObjReq * o) {
    Elem * * lp = NewMenu_linkPanels;
    ObjReq * par = o->parent;
    if (((par == NULL) || (J2C_ALEN(lp) == 0))) {
        return NULL;
    }
    int32_t group = NewMenu_groupOf(o);
    int32_t idx = (-1);
    for (int32_t i = 0; ((i < par->iLinkNum) && (i < J2C_ALEN(par->lnk))); (i++)) {
        {
        if ((par->lnk[i] == o)) {
            {
            (idx = i);
            break;
            }
        }
        }
    }
    for (int32_t i = (J2C_ALEN(lp) - 1); (i >= 0); (i--)) {
        {
        Elem * e = lp[i];
        if ((e->group != group)) {
            continue;
        }
        if (((e->actor >= 0) && (e->actor != par->acttype))) {
            continue;
        }
        if (((e->act >= 0) && (e->act != par->ano))) {
            continue;
        }
        if (((e->atx != NewMenu_NONE) && (e->atx != (((par->valueAnchorX != INT32_MIN) ? par->valueAnchorX : par->x) >> 16)))) {
            continue;
        }
        if (((e->aty != NewMenu_NONE) && (e->aty != (par->y >> 16)))) {
            continue;
        }
        if (((e->link >= 0) && (e->link != idx))) {
            continue;
        }
        if (((e->lano >= 0) && (e->lano != o->ano))) {
            continue;
        }
        return e;
        }
    }
    return NULL;
}
