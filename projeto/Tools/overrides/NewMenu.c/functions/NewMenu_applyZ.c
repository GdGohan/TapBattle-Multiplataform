void NewMenu_applyZ(ObjReq * * tab, int32_t n) {
    bool any = NewMenu_anyZ(NewMenu_recs) || NewMenu_anyZ(NewMenu_lrecs);
    if ((((!any) || (n < 2)) || (n > J2C_ALEN(tab)))) {
        return;
    }
    int32_t * key = J2C_NEWARR(int32_t, n);
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if ((o == NULL)) {
            return;
        }
        ObjReq * root = ((o->parent != NULL) ? o->parent : o);
        Rec * r = (Rec *)J2CMap_get(NewMenu_recs, root);
        Rec * lr = NewMenu_linkRecOf(o);
        int32_t z = 0;
        if (((r != NULL) && r->p->pvisible)) {
            (z += r->p->z);
        }
        if (((lr != NULL) && lr->p->pvisible)) {
            (z += lr->p->z);
        }
        (key[i] = ((o->prio - o->iActPrio) + z));
        }
    }
    for (int32_t i = 1; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        int32_t k = key[i];
        int32_t j = (i - 1);
        while (((j >= 0) && (key[j] > k))) {
            {
            (tab[(j + 1)] = tab[j]);
            (key[(j + 1)] = key[j]);
            (j--);
            }
        }
        (tab[(j + 1)] = o);
        (key[(j + 1)] = k);
        }
    }
}
