ObjReq * TCBManajer_GetNewObj(TCBManajer *self, GlobalWork * var1) {
    ObjReq * var3 = self->ObjStockNext;
    (self->ObjStockNext = self->ObjStockNext->next);
    if ((self->ObjStockNext == NULL)) {
        {
        (var3 = NULL);
        }
    } else {
        {
        (var3->prev = NULL);
        (var3->next = NULL);
        (var3->pooled = false);
        (var3->dbg = NULL);
        for (int32_t var2 = 0; (var2 < 13); (++var2)) {
            {
            (var3->lnk[var2] = NULL);
            }
        }
        (var3->x = 0);
        (var3->y = 0);
        (var3->z = 0);
        (var3->ox = 0);
        (var3->oy = 0);
        (var3->ano = (-1));
        (var3->img = 0);
        (var3->time = 0);
        (var3->apt = 0);
        (var3->wObjFlag = 0);
        (var3->wActFlag = 0);
        (var3->prio = (-1));
        (var3->pal = 0);
        (var3->bx = 0);
        (var3->by = 0);
        (var3->parent = NULL);
        (var3->valueAnchorX = (-2147483647 - 1));
        (var3->iActPrio = 0);
        (var3->iXSpeed = 0);
        (var3->iYSpeed = 0);
        (var3->iXAccel = 0);
        (var3->iYAccel = 0);
        (var3->iLinkNum = 0);
        (var3->iAlpha = 0);
        (var3->iGlobalAlpha = 0);
        (var3->se = (-1));
        (var3->iXZoom = 100);
        (var3->iYZoom = 100);
        (var3->iXZoomObj = 100);
        (var3->iYZoomObj = 100);
        (var3->iOffsetSprXPos = 0);
        (var3->iOffsetSprYPos = 0);
        (var3->iOffsetSprXSize = 0);
        (var3->iOffsetSprYSize = 0);
        (var3->iSpriteFlag = 0);
        if ((self->pObjReqBuffer == NULL)) {
            {
            (self->pObjReqBuffer = var3);
            (var3->next = NULL);
            (var3->prev = NULL);
            (self->iObjNum = 1);
            }
        } else {
            {
            (var3->next = self->pObjReqBuffer);
            (self->pObjReqBuffer->prev = var3);
            (var3->prev = NULL);
            (self->pObjReqBuffer = var3);
            (++self->iObjNum);
            }
        }
        }
    }
    return var3;
}
