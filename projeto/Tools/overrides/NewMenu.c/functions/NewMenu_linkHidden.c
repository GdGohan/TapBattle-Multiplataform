bool NewMenu_linkHidden(ObjReq * o) {
    if ((J2CMap_size(NewMenu_hiddenLinks) == 0)) {
        return false;
    }
    ObjReq * q = o;
    for (int32_t i = 0; ((i < 4) && (q != NULL)); (i++), (q = q->parent)) {
        {
        if (J2CMap_has(NewMenu_hiddenLinks, q)) {
            return true;
        }
        }
    }
    return false;
}
