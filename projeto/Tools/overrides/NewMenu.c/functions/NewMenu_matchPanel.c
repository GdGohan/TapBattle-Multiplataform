Elem * NewMenu_matchPanel(ObjReq * root, int32_t group) {
    Elem * * pl = NewMenu_panels;
    for (int32_t i = (J2C_ALEN(pl) - 1); (i >= 0); (i--)) {
        {
        Elem * e = pl[i];
        if ((e->group != group)) {
            continue;
        }
        if (((e->actor >= 0) && (e->actor != root->acttype))) {
            continue;
        }
        if (((e->act >= 0) && (e->act != root->ano))) {
            continue;
        }
        if (((e->atx != NewMenu_NONE) && (e->atx != (((root->valueAnchorX != INT32_MIN) ? root->valueAnchorX : root->x) >> 16)))) {
            continue;
        }
        if (((e->aty != NewMenu_NONE) && (e->aty != (root->y >> 16)))) {
            continue;
        }
        return e;
        }
    }
    return NULL;
}
