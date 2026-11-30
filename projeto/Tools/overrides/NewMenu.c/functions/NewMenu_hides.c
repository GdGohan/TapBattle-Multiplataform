bool NewMenu_hides(ObjReq * o) {
    if (((((!NewMenu_hideNow) && (!NewMenu_optScanGroupsNow)) && (J2CMap_size(NewMenu_hiddenRoots) == 0)) && (J2CMap_size(NewMenu_hiddenLinks) == 0))) {
        return false;
    }
    if (((!(J2CMap_size(NewMenu_hiddenRoots) == 0)) && J2CMap_has(NewMenu_hiddenRoots, ((o->parent != NULL) ? o->parent : o)))) {
        return true;
    }
    if (NewMenu_linkHidden(o)) {
        return true;
    }
    if (((!NewMenu_hideNow) && (!NewMenu_optScanGroupsNow))) {
        return false;
    }
    int32_t p = NewMenu_groupOf(o);
    if (NewMenu_optScanGroupsNow) {
        {
        NewMenu_noteGroup(p);
        NewMenu_noteObj(o, p);
        }
    }
    if ((!NewMenu_hideNow)) {
        return false;
    }
    int32_t * hg = NewMenu_hideGroups;
    for (int32_t i = 0; (i < J2C_ALEN(hg)); (i++)) {
        if ((hg[i] == p)) {
            return true;
        }
    }
    return false;
}
