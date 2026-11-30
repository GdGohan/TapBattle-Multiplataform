void NewMenu_beginObjectsCore(ObjReq * * tab, int32_t n) {
    NewMenu_endObjects();
    (NewMenu_arrowPrev = NULL);
    (NewMenu_arrowNext = NULL);
    J2CMap_clear(NewMenu_hiddenRoots);
    J2CMap_clear(NewMenu_hiddenLinks);
    J2CMap_clear(NewMenu_lrecs);
    J2CMap_clear(NewMenu_recs);
    if ((!NewMenu_enabled())) {
        {
        (NewMenu_hideNow = false);
        (NewMenu_optScanGroupsNow = false);
        return;
        }
    }
    bool st = NewMenu_hideState();
    (NewMenu_hideNow = ((J2C_ALEN(NewMenu_hideGroups) > 0) && st));
    (NewMenu_optScanGroupsNow = (NewMenu_optScanGroups && st));
    Elem * * pl = NewMenu_panels;
    Elem * * lpl = NewMenu_linkPanels;
    if (((((J2C_ALEN(pl) == 0) && (J2C_ALEN(lpl) == 0)) || (!NewMenu_panelState())) || (tab == NULL))) {
        return;
    }
    if ((J2C_ALEN(lpl) > 0)) {
        {
        for (int32_t i = 0; (i < n); (i++)) {
            {
            ObjReq * o = tab[i];
            if ((((o == NULL) || (o->parent == NULL)) || J2CMap_has(NewMenu_lrecs, o))) {
                continue;
            }
            Elem * lp = NewMenu_matchLink(o);
            if ((lp == NULL)) {
                continue;
            }
            Rec * lr = Rec_new();
            (lr->p = lp);
            (lr->ax = o->x);
            (lr->ay = o->y);
            J2CMap_put(NewMenu_lrecs, o, lr);
            if ((!lp->pvisible)) {
                J2CMap_put(NewMenu_hiddenLinks, o, (void *)1);
            }
            }
        }
        }
    }
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if ((o == NULL)) {
            continue;
        }
        ObjReq * root = ((o->parent != NULL) ? o->parent : o);
        if (J2CMap_has(NewMenu_recs, root)) {
            continue;
        }
        Elem * p = NewMenu_matchPanel(root, NewMenu_groupOf(o));
        if ((p == NULL)) {
            continue;
        }
        Rec * r = Rec_new();
        (r->p = p);
        (r->ax = root->x);
        (r->ay = root->y);
        (r->zx = root->iXZoomObj);
        (r->zy = root->iYZoomObj);
        (r->zeroOff = ((root->valueAnchorX != INT32_MIN) ? (root->x - root->valueAnchorX) : 0));
        J2CMap_put(NewMenu_recs, root, r);
        if ((!p->pvisible)) {
            J2CMap_put(NewMenu_hiddenRoots, root, (void *)1);
        }
        }
    }
    if (((J2CMap_size(NewMenu_recs) == 0) && (J2CMap_size(NewMenu_lrecs) == 0))) {
        return;
    }
    NewMenu_applyZ(tab, n);
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if ((o == NULL)) {
            continue;
        }
        ObjReq * root = ((o->parent != NULL) ? o->parent : o);
        Rec * r = (Rec *)J2CMap_get(NewMenu_recs, root);
        if (((r != NULL) && (!r->p->pvisible))) {
            continue;
        }
        Rec * lr = NewMenu_linkRecOf(o);
        if (((lr != NULL) && (!lr->p->pvisible))) {
            continue;
        }
        if (((r == NULL) && (lr == NULL))) {
            continue;
        }
        if ((NewMenu_savedN == J2C_ALEN(NewMenu_savedObj))) {
            {
            (NewMenu_savedObj = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
            (NewMenu_savedX = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
            (NewMenu_savedY = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
            }
        }
        (NewMenu_savedObj[NewMenu_savedN] = o);
        (NewMenu_savedX[NewMenu_savedN] = o->x);
        (NewMenu_savedY[NewMenu_savedN] = o->y);
        (NewMenu_savedN++);
        if ((r != NULL)) {
            {
            Elem * p = r->p;
            int32_t nax = ((p->hasX ? ((p->x << 16) + r->zeroOff) : r->ax) + (p->pdx << 16));
            int32_t nay = ((p->hasY ? (p->y << 16) : r->ay) + (p->pdy << 16));
            (o->x = (nax + ((int32_t)(((((int64_t)((o->x - r->ax))) * p->sx) / 100LL)))));
            (o->y = (nay + ((int32_t)(((((int64_t)((o->y - r->ay))) * p->sy) / 100LL)))));
            if (((o == root) && ((p->sx != 100) || (p->sy != 100)))) {
                {
                if ((NewMenu_savedRn == J2C_ALEN(NewMenu_savedRoot))) {
                    {
                    (NewMenu_savedRoot = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
                    (NewMenu_savedZx = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
                    (NewMenu_savedZy = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
                    }
                }
                (NewMenu_savedRoot[NewMenu_savedRn] = root);
                (NewMenu_savedZx[NewMenu_savedRn] = root->iXZoomObj);
                (NewMenu_savedZy[NewMenu_savedRn] = root->iYZoomObj);
                (NewMenu_savedRn++);
                int32_t zx = ((root->iXZoomObj > 0) ? root->iXZoomObj : 100);
                int32_t zy = ((root->iYZoomObj > 0) ? root->iYZoomObj : 100);
                (root->iXZoomObj = fmax(1, ((zx * p->sx) / 100)));
                (root->iYZoomObj = fmax(1, ((zy * p->sy) / 100)));
                }
            }
            }
        }
        if ((lr != NULL)) {
            {
            (o->x += (lr->p->pdx << 16));
            (o->y += (lr->p->pdy << 16));
            }
        }
        }
    }
}
