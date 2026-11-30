Rec * NewMenu_linkRecOf(ObjReq * o) {
    if ((J2CMap_size(NewMenu_lrecs) == 0)) {
        return NULL;
    }
    ObjReq * q = o;
    for (int32_t i = 0; ((i < 4) && (q != NULL)); (i++), (q = q->parent)) {
        {
        Rec * r = (Rec *)J2CMap_get(NewMenu_lrecs, q);
        if ((r != NULL)) {
            return r;
        }
        }
    }
    return NULL;
}
