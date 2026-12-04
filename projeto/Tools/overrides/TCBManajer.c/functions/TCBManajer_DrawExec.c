void TCBManajer_DrawExec(TCBManajer *self, GlobalWork * var1) {
    int32_t var3;
    int32_t var4;
    /* A inicialização Java garante estes objetos antes do primeiro frame. O
     * bootstrap PSP pode chegar aqui durante uma falha/interrupção de Init;
     * restabelecer a mesma invariável é preferível a desreferenciar NULL. */
    if ((self == NULL) || (var1 == NULL) || (var1->gl == NULL)) {
        return;
    }
    if ((self->stringTexture == NULL)) {
        self->stringTexture = J2C_NEWARR(StringTexture *, 2);
        if ((self->stringTexture != NULL)) {
            self->stringTexture[0] = StringTexture_new();
            self->stringTexture[1] = StringTexture_new();
        }
    }
    if ((self->stringTexture == NULL)) {
        return;
    }
    if (TCBManajer_bDrawLoading) {
        {
        if (Utility_OldLoading()) {
            {
            if ((self->loadingImage == NULL)) {
                {
                (self->loadingImage = AndroidGLTexture_new__1());
                }
            }
            if ((AndroidGLTexture_GetImage(self->loadingImage) == 0)) {
                {
                /* J2C_REVIEW: try/catch aproximado */
                int8_t * pbyRet = Utility_readDataRaw(var1->context, "loading.png");
                AndroidGLTexture_loadTexture__4(self->loadingImage, var1->gl, pbyRet, 0, J2C_ALEN(pbyRet), true);
                J2C_TODO("try/catch não traduzido", "Throwable");
                }
            }
            (TCBManajer_iDrawLoadingOffsetCount++);
            if ((TCBManajer_iDrawLoadingOffsetCount > 2)) {
                {
                (TCBManajer_iDrawLoadingOffsetCount = 0);
                (TCBManajer_iDrawLoadingOffset = ((TCBManajer_iDrawLoadingOffset + 1) % 3));
                }
            }
            float __uy = (0.125f * TCBManajer_iDrawLoadingOffset);
            (TCBManajer___coord[0] = 0.0f);
            (TCBManajer___coord[1] = __uy);
            (TCBManajer___coord[2] = 0.0f);
            (TCBManajer___coord[3] = (__uy + 0.125f));
            (TCBManajer___coord[4] = (0.0f + 1.0f));
            (TCBManajer___coord[5] = (__uy + 0.125f));
            (TCBManajer___coord[8] = (0.0f + 1.0f));
            (TCBManajer___coord[9] = __uy);
            int32_t __x = (var1->iScreenDrawOffsetX + 352);
            int32_t __y = (var1->iScreenDrawOffsetY + 300);
            (TCBManajer___vertex[0] = __x);
            (TCBManajer___vertex[1] = (-__y));
            (TCBManajer___vertex[2] = __x);
            (TCBManajer___vertex[3] = (-(__y + 16)));
            (TCBManajer___vertex[4] = (__x + 128));
            (TCBManajer___vertex[5] = (-(__y + 16)));
            (TCBManajer___vertex[8] = (__x + 128));
            (TCBManajer___vertex[9] = (-__y));
            Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 3);
            Graphics2D_setColor(Graphics2D_getInstance(), var1->gl, 255, 255, 255, 255);
            Graphics2D_drawTexture__2(Graphics2D_getInstance(), var1->gl, AndroidGLTexture_GetImage(self->loadingImage), TCBManajer___vertex, TCBManajer___coord);
            Graphics2D_clearMatrix(Graphics2D_getInstance(), var1->gl);
            Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 0);
            }
        } else {
            {
            if (((self->loadingImages == NULL) && (!TCBManajer_loadingOverlayOn))) {
                {
                const char * newLoading = Utility_AnimatedLoading();
                bool nL = ((newLoading != NULL) && (!Str_isEmpty(newLoading)));
                if ((nL && LoadingOverlay_prepare(var1->context, newLoading))) {
                    {
                    (TCBManajer_loadingOverlayOn = true);
                    LoadingOverlay_show();
                    }
                } else {
                    {
                    (self->loadingImages = TCBManajer_loadLoadingTextures(self, var1, TCBManajer_loadingfiles));
                    (TCBManajer_currentImageIndex = 0);
                    (TCBManajer_lastSwitchTime = J2C_millis());
                    (TCBManajer_switchInterval = 25);
                    }
                }
                }
            }
            if (((!TCBManajer_loadingOverlayOn) && (J2C_ALEN(self->loadingImages) > 1))) {
                {
                int64_t currentTime = J2C_millis();
                if (((currentTime - TCBManajer_lastSwitchTime) >= TCBManajer_switchInterval)) {
                    {
                    (TCBManajer_currentImageIndex = ((TCBManajer_currentImageIndex + 1) % J2C_ALEN(self->loadingImages)));
                    (TCBManajer_lastSwitchTime = currentTime);
                    }
                }
                if ((TCBManajer_currentImageIndex >= J2C_ALEN(self->loadingImages))) {
                    (TCBManajer_currentImageIndex = 0);
                }
                AndroidGLTexture * curLoading = self->loadingImages[TCBManajer_currentImageIndex];
                if (((curLoading != NULL) && (AndroidGLTexture_GetImage(curLoading) != 0))) {
                    {
                    int32_t w = AndroidGLTexture_GetWidth(curLoading);
                    int32_t h = AndroidGLTexture_GetHeight(curLoading);
                    (TCBManajer___coord[0] = 0.0f);
                    (TCBManajer___coord[1] = 0.0f);
                    (TCBManajer___coord[2] = 0.0f);
                    (TCBManajer___coord[3] = 1.0f);
                    (TCBManajer___coord[4] = 1.0f);
                    (TCBManajer___coord[5] = 1.0f);
                    (TCBManajer___coord[8] = 1.0f);
                    (TCBManajer___coord[9] = 0.0f);
                    int32_t screenW = var1->iScreenScalWidth;
                    int32_t screenH = var1->iScreenScalHeight;
                    (var3 = (var1->iScreenDrawOffsetX - (w - 480)));
                    (var4 = (var1->iScreenDrawOffsetY - (h - screenH)));
                    (TCBManajer___vertex[0] = var3);
                    (TCBManajer___vertex[1] = (-var4));
                    (TCBManajer___vertex[2] = var3);
                    (TCBManajer___vertex[3] = (-(var4 + h)));
                    (TCBManajer___vertex[4] = (var3 + w));
                    (TCBManajer___vertex[5] = (-(var4 + h)));
                    (TCBManajer___vertex[8] = (var3 + w));
                    (TCBManajer___vertex[9] = (-var4));
                    Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 3);
                    Graphics2D_setColor(Graphics2D_getInstance(), var1->gl, 255, 255, 255, 255);
                    Graphics2D_drawTexture__2(Graphics2D_getInstance(), var1->gl, AndroidGLTexture_GetImage(curLoading), TCBManajer___vertex, TCBManajer___coord);
                    Graphics2D_clearMatrix(Graphics2D_getInstance(), var1->gl);
                    Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 0);
                    }
                }
                }
            }
            }
        }
        }
    } else {
        {
        if ((self->loadingImages != NULL)) {
            {
            TCBManajer_disposeLoadingImages(self, var1);
            }
        }
        if (TCBManajer_loadingOverlayOn) {
            {
            (TCBManajer_loadingOverlayOn = false);
            LoadingOverlay_hide();
            }
        }
        if ((self->stringTexture[0] != NULL)) {
            {
            StringTexture_flash(self->stringTexture[0], var1->gl);
            }
        }
        if ((self->stringTexture[1] != NULL)) {
            {
            StringTexture_flash(self->stringTexture[1], var1->gl);
            }
        }
        int8_t var20 = 0;
        (var3 = 0);
        ObjReq * var22 = self->pObjReqBuffer;
        int32_t var8;
        int32_t var21;
        if (TCBManajer_bTaskSkip) {
            {
            (var4 = 0);
            while (true) {
                {
                (var8 = var3);
                if ((var4 >= self->iObjNum)) {
                    {
                    break;
                    }
                }
                (var21 = var3);
                if ((var22->prio >= 24576)) {
                    {
                    (self->SortTable[var3] = var22);
                    (var21 = (var3 + 1));
                    }
                }
                (var22 = var22->next);
                (++var4);
                (var3 = var21);
                }
            }
            }
        } else {
            {
            int8_t var5 = 0;
            (var3 = var20);
            (var4 = var5);
            while (true) {
                {
                (var8 = var3);
                if ((var4 >= self->iObjNum)) {
                    {
                    break;
                    }
                }
                (var21 = var3);
                if ((var22->prio != (-1))) {
                    {
                    (self->SortTable[var3] = var22);
                    (var21 = (var3 + 1));
                    }
                }
                (var22 = var22->next);
                (++var4);
                (var3 = var21);
                }
            }
            }
        }
        int32_t var6;
        int32_t var7;
        PROF_BEGIN(PROF_SORT);
        for ((var3 = 0); (var3 < (var8 - 1)); (++var3)) {
            {
            (var21 = (self->SortTable[var3]->prio - self->SortTable[var3]->iActPrio));
            for ((var4 = (var3 + 1)); (var4 < var8); (var21 = var6)) {
                {
                {
                (var7 = (self->SortTable[var4]->prio - self->SortTable[var4]->iActPrio));
                if ((var7 >= var21)) {
                    {
                    (var6 = var21);
                    if ((var7 != var21)) {
                        {
                        goto J2C_BRK_1;
                        }
                    }
                    (var6 = var21);
                    if ((self->SortTable[var4]->iTaskPrio > self->SortTable[var3]->iTaskPrio)) {
                        {
                        goto J2C_BRK_1;
                        }
                    }
                    }
                }
                (var22 = self->SortTable[var3]);
                (self->SortTable[var3] = self->SortTable[var4]);
                (self->SortTable[var4] = var22);
                (var6 = var7);
                }
                J2C_BRK_1:;
                (++var4);
                }
            }
            }
        }
        /* J2C_REVIEW: try/catch aproximado */
        PROF_END(PROF_SORT);
        NewMenu_beginObjects(self->SortTable, var8);
        PROF_BEGIN(PROF_NMBACK); NewMenu_drawBack(var1); PROF_END(PROF_NMBACK);
        J2C_TODO("try/catch não traduzido", "Throwable");
        PROF_BEGIN(PROF_NMINL);
        for (int32_t var9 = 0; (var9 < var8); (++var9)) {
            {
            /* J2C_REVIEW: try/catch aproximado */
            NewMenu_drawInline(var1, var9);
            J2C_TODO("try/catch não traduzido", "Throwable");
            (var22 = self->SortTable[var9]);
<<<<<<< HEAD
=======
            Stereo_layer(var22->prio);   /* profundidade da camada (estereo: gles_stereo.c) */
>>>>>>> deec5fe (commit)
            (var22->wObjFlag &= (-5));
            (var22->wObjFlag |= 64);
            if ((var22->parent != NULL)) {
                {
                if ((((var22->parent->wObjFlag & 1) != 0) || ((var22->wObjFlag & 1) != 0))) {
                    {
                    continue;
                    }
                }
                }
            } else if (((var22->wObjFlag & 1) != 0)) {
                {
                continue;
                }
            }
            if (NewMenu_hides(var22)) {
                continue;
            }
<<<<<<< HEAD
=======
            if (Stereo_coversBack(var22->prio, var22->acttype, var22->wObjFlag)) {   /* camera no lugar do cenario (tcb_camera.c) */
                continue;
            }
>>>>>>> deec5fe (commit)
            int32_t var10;
            int32_t var11;
            int32_t var12;
            int32_t var13;
            int32_t var14;
            if (((var22->acttype & 1044480) != 0)) {
                {
                if ((((var22->x >> 16) < 480) && ((var22->y >> 16) < 320))) {
                    {
                    (var7 = var22->pal);
                    (var21 = var22->pal);
                    (var10 = var22->pal);
                    (var3 = var22->pal);
                    if (((var22->acttype & 0x8000) == 0)) {
                        {
                        if (((var22->acttype & 262144) != 0)) {
                            {
                            if ((self->imageTexture != NULL)) {
                                {
                                (var3 = var22->x);
                                (var21 = var1->iScreenDrawOffsetX);
                                (var7 = var22->y);
                                (var4 = var1->iScreenDrawOffsetY);
                                (var6 = AndroidGLTexture_GetImage(self->imageTexture));
                                if ((var6 != 0)) {
                                    {
                                    Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 0);
                                    Graphics2D_drawTexture__0(Graphics2D_getInstance(), var1->gl, var6, (var3 + var21), (var7 + var4), var22->Work[2], var22->Work[3], (((float)(var22->Work[0])) / ((float)(AndroidGLTexture_GetWidth(self->imageTexture)))), (((float)(var22->Work[1])) / ((float)(AndroidGLTexture_GetHeight(self->imageTexture)))), (((float)(var22->Work[2])) / ((float)(AndroidGLTexture_GetWidth(self->imageTexture)))), (((float)(var22->Work[3])) / ((float)(AndroidGLTexture_GetHeight(self->imageTexture)))));
                                    }
                                }
                                }
                            }
                            }
                        } else if (((var22->acttype & 131072) != 0)) {
                            {
                            (var21 = var22->Work[4]);
                            (var7 = StringTexture_GetImage(self->stringTexture[var21]));
                            if ((var7 != 0)) {
                                {
                                (var3 = var22->x);
                                (var6 = var1->iScreenDrawOffsetX);
                                (var4 = var22->y);
                                (var10 = var1->iScreenDrawOffsetY);
                                if ((var22->iGlobalAlpha == 255)) {
                                    {
                                    Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 3);
                                    }
                                } else {
                                    {
                                    Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 0);
                                    }
                                }
                                Graphics2D_setColor(Graphics2D_getInstance(), var1->gl, 255, 255, 255, 255);
                                Graphics2D_setColorGl(Graphics2D_getInstance(), var1->gl, 255, 255, 255, var22->iGlobalAlpha);
                                Graphics2D_drawTexture__0(Graphics2D_getInstance(), var1->gl, var7, (var3 + var6), (var4 + var10), var22->Work[2], var22->Work[3], (((float)(var22->Work[0])) / ((float)(StringTexture_GetWidth(self->stringTexture[var21])))), (((float)(var22->Work[1])) / ((float)(StringTexture_GetHeight(self->stringTexture[var21])))), (((float)(var22->Work[2])) / ((float)(StringTexture_GetWidth(self->stringTexture[var21])))), (((float)(var22->Work[3])) / ((float)(StringTexture_GetHeight(self->stringTexture[var21])))));
                                Graphics2D_setColorGl(Graphics2D_getInstance(), var1->gl, 255, 255, 255, 255);
                                }
                            }
                            }
                        } else if (((var22->acttype & 8192) == 0)) {
                            {
                            if (((var22->acttype & 65536) != 0)) {
                                {
                                Graphics2D_clearMatrix(Graphics2D_getInstance(), var1->gl);
                                if ((var22->Work[6] != 0)) {
                                    {
                                    Graphics2D_setMatrix(Graphics2D_getInstance(), var1->gl, ((int32_t)((var1->fScreenGameScale * ((float)(var22->Work[3]))))), ((int32_t)((var1->fScreenGameScale * ((float)(var22->Work[4]))))), ((int32_t)((var1->fScreenGameScale * ((float)(var22->Work[5]))))), var22->Work[0], var22->Work[1], var22->Work[2]);
                                    }
                                }
                                }
                            } else {
                                {
                                (var13 = var22->x);
                                (var6 = var1->iScreenDrawOffsetX);
                                (var11 = var22->y);
                                (var4 = var1->iScreenDrawOffsetY);
                                (var12 = var22->ox);
                                (var14 = var22->oy);
                                Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 0);
                                Graphics2D_setColor(Graphics2D_getInstance(), var1->gl, ((var21 & 16711680) >> 16), ((var10 & 0xff00) >> 8), (var3 & 255), (255 - ((var7 & (-16777216)) >> 24)));
                                if (((var22->acttype & 4096) != 0)) {
                                    {
                                    Graphics2D_drawFillRect(Graphics2D_getInstance(), var1->gl, ((var13 >> 16) + var6), ((var11 >> 16) + var4), (var12 >> 16), (var14 >> 16));
                                    }
                                }
                                }
                            }
                            }
                        }
                        }
                    }
                    }
                }
                }
            } else {
                {
                int32_t var16 = ((var22->x >> 16) + var1->iScreenDrawOffsetX);
                int32_t var17 = ((var22->y >> 16) + var1->iScreenDrawOffsetY);
                if ((var22->img == (-1))) {
                    {
                    if (((var16 >= 0) && (var16 >= 480))) {
                        {
                        }
                    }
                    }
                } else if ((var22->apt == 0)) {
                    {
                    if (((var16 >= 0) && (var16 >= 480))) {
                        {
                        }
                    }
                    }
                } else {
                    {
                    if ((Effects_ready && ((var22->acttype == 5) || (var22->acttype == 0)))) {
                        PROF_BEGIN(PROF_WEATHER); TCBManajer_playWeatherEffect(self, var1); PROF_END(PROF_WEATHER);
                    }
                    if (((var22->acttype == 3) || (var22->acttype == 4))) {
                        PROF_BEGIN(PROF_SHADOW); ShadowBlob_draw(var1, (var22->acttype - 3)); PROF_END(PROF_SHADOW);
                    }
                    (var4 = (var22->wActFlag & 48));
                    if ((var22->parent != NULL)) {
                        {
                        (var3 = var4);
                        if (((var22->parent->wObjFlag & 16) != 0)) {
                            {
                            (var3 = (var4 ^ 16));
                            }
                        }
                        (var4 = var3);
                        if (((var22->parent->wObjFlag & 32) != 0)) {
                            {
                            (var4 = (var3 ^ 32));
                            }
                        }
                        }
                    } else {
                        {
                        (var4 = ((var4 ^ (var22->wObjFlag & 16)) ^ (var22->wObjFlag & 32)));
                        }
                    }
                    (var7 = var22->ox);
                    (var10 = var22->bx);
                    (var21 = var22->oy);
                    int32_t var15 = var22->by;
                    (var6 = var22->iXZoom);
                    (var3 = var22->iYZoom);
                    if ((var22->parent != NULL)) {
                        {
                        (TCBManajer_iDrawXZoom = var6);
                        (TCBManajer_iDrawYZoom = var3);
                        (TCBManajer_iDrawAlpha = var22->parent->iAlpha);
                        (TCBManajer_iDrawObjFlag = var22->parent->wObjFlag);
                        (TCBManajer_iDrawXZoom = ((TCBManajer_iDrawXZoom * var22->parent->iXZoomObj) / 100));
                        (TCBManajer_iDrawYZoom = ((TCBManajer_iDrawYZoom * var22->parent->iYZoomObj) / 100));
                        (var3 = ((var22->parent->iXZoomObj * var7) / 100));
                        (var6 = ((var22->parent->iYZoomObj * var21) / 100));
                        (var22->iGlobalAlpha = var22->parent->iGlobalAlpha);
                        }
                    } else {
                        {
                        (TCBManajer_iDrawXZoom = var6);
                        (TCBManajer_iDrawYZoom = var3);
                        (TCBManajer_iDrawAlpha = var22->iAlpha);
                        (TCBManajer_iDrawObjFlag = var22->wObjFlag);
                        (TCBManajer_iDrawXZoom = ((TCBManajer_iDrawXZoom * var22->iXZoomObj) / 100));
                        (TCBManajer_iDrawYZoom = ((TCBManajer_iDrawYZoom * var22->iYZoomObj) / 100));
                        (var3 = ((var22->iXZoomObj * var7) / 100));
                        (var6 = ((var22->iYZoomObj * var21) / 100));
                        }
                    }
                    (var13 = var3);
                    (var14 = var6);
                    (var12 = var10);
                    (var11 = var15);
                    if (((var22->wObjFlag & 2) == 0)) {
                        {
                        (var7 = var3);
                        (var21 = var10);
                        if (((var4 & 16) != 0)) {
                            {
                            (var7 = (-var3));
                            (var21 = (-var10));
                            }
                        }
                        (var13 = var7);
                        (var14 = var6);
                        (var12 = var21);
                        (var11 = var15);
                        if (((var4 & 32) != 0)) {
                            {
                            (var14 = (-var6));
                            (var11 = (-var15));
                            (var12 = var21);
                            (var13 = var7);
                            }
                        }
                        }
                    }
                    if (((var22->wObjFlag & 2) != 0)) {
                        {
                        if ((var22->iSpriteFlag != 0)) {
                            {
                            PROF_BEGIN(PROF_SPR); TCBManajer_DrawSprite(self, var1, var22, var16, var17, var4, TCBManajer_iDrawXZoom, TCBManajer_iDrawXZoom); PROF_END(PROF_SPR);
                            }
                        }
                        }
                    } else {
                        {
                        (TCBManajer_bDrawPiece = false);
                        if ((var22->iSpriteFlag != 0)) {
                            {
                            PROF_BEGIN(PROF_SPR); TCBManajer_DrawSprite(self, var1, var22, var16, var17, var4, TCBManajer_iDrawXZoom, TCBManajer_iDrawXZoom); PROF_END(PROF_SPR);
                            }
                        } else {
                            {
                            (TCBManajer_bDrawImage = true);
                            PROF_BEGIN(PROF_SPR); TCBManajer_DrawImage(self, var1, var22, var16, var17, var4, var13, var14, var12, var11, var4, TCBManajer_iDrawXZoom, TCBManajer_iDrawYZoom); PROF_END(PROF_SPR);
                            (TCBManajer_bDrawImage = false);
                            }
                        }
                        if ((!TCBManajer_bDrawPiece)) {
                            {
                            }
                        }
                        }
                    }
<<<<<<< HEAD
                    if (NewsData_draw) {
                        PROF_BEGIN(PROF_NEWS); NewsData_drawBanner(var1); PROF_END(PROF_NEWS);
                    }
                    if ((((Utility_useM || TCBManajer_bPause) && (Utility_whiteBall != NULL)) && Utility_whiteBall->use)) {
                        PROF_BEGIN(PROF_WB); WhiteBallController_drawWhiteBall(Utility_whiteBall, var1->gl, var1); PROF_END(PROF_WB);
                    }
=======
>>>>>>> deec5fe (commit)
                    }
                }
                }
            }
            }
        }
        /* J2C_REVIEW: try/catch aproximado */
        PROF_END(PROF_NMINL);
<<<<<<< HEAD
=======
        Stereo_screen();
>>>>>>> deec5fe (commit)
        NewMenu_drawInlineRest(var1);
        J2C_TODO("try/catch não traduzido", "Throwable");
        Graphics2D_clearMatrix(Graphics2D_getInstance(), var1->gl);
        Graphics2D_drawMode(Graphics2D_getInstance(), var1->gl, 0);
<<<<<<< HEAD
        NewMenu_endObjects();
        /* J2C_REVIEW: try/catch aproximado */
        PROF_BEGIN(PROF_NMDRAW); NewMenu_draw(var1); PROF_END(PROF_NMDRAW);
=======
        /* uma vez por quadro, por cima dos objetos (o Java repetia depois de cada objeto: ~25 vezes) */
        if (NewsData_draw) {
            PROF_BEGIN(PROF_NEWS); NewsData_drawBanner(var1); PROF_END(PROF_NEWS);
        }
        if ((((Utility_useM || TCBManajer_bPause) && (Utility_whiteBall != NULL)) && Utility_whiteBall->use)) {
            PROF_BEGIN(PROF_WB); WhiteBallController_drawWhiteBall(Utility_whiteBall, var1->gl, var1); PROF_END(PROF_WB);
        }
        NewMenu_endObjects();
        /* J2C_REVIEW: try/catch aproximado */
        PROF_BEGIN(PROF_NMDRAW); NewMenu_draw(var1); PROF_END(PROF_NMDRAW);
        if (!TCBManajer_bPause && Utility_battleCursor() && (Utility_whiteBall != NULL)) {   /* sem toque e sem os botoes na tela (choque de poderes): cursor por cima de tudo */
            WhiteBallController_drawWhiteBall(Utility_whiteBall, var1->gl, var1);
        }
>>>>>>> deec5fe (commit)
        J2C_TODO("try/catch não traduzido", "Throwable");
        if ((TCBManajer_iFade != 0)) {
            {
            Graphics2D_setColor(Graphics2D_getInstance(), var1->gl, TCBManajer_iFadeR, TCBManajer_iFadeG, TCBManajer_iFadeB, TCBManajer_iFade);
            Graphics2D_drawFillRect(Graphics2D_getInstance(), var1->gl, ((int32_t)((-284.0f))), ((int32_t)((-160.0f))), ((int32_t)(568.0f)), ((int32_t)(320.0f)));
            }
        }
        (Graphics2D_getInstance()->iFlashCount = 0);
        }
    }
}
