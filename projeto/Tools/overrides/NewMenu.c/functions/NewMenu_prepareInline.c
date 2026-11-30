void NewMenu_prepareInline(ObjReq * * tab, int32_t n) {
    (NewMenu_inlineOn = false);
    (NewMenu_inlineNext = 0);
    (NewMenu_inlineHandled = false);
    Elem * * il = NewMenu_inlineEls;
    if (((((((J2C_ALEN(il) == 0) || (tab == NULL)) || (n <= 0)) || (n > J2C_ALEN(tab))) || (!NewMenu_enabled())) || (!NewMenu_elemVisible()))) {
        return;
    }
    if ((J2C_ALEN(NewMenu_inlineKeys) < n)) {
        (NewMenu_inlineKeys = J2C_NEWARR(int32_t, (n + 64)));
    }
    int32_t last = INT32_MIN;
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if ((o != NULL)) {
            {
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
            (last = ((o->prio - o->iActPrio) + z));
            }
        }
        (NewMenu_inlineKeys[i] = last);
        }
    }
    (NewMenu_inlineOn = true);
    (NewMenu_inlineHandled = true);
}
