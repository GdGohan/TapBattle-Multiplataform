bool TCBManajer_Init(TCBManajer *self, GlobalWork * var1) {
    /* J2C_REVIEW: try/catch aproximado */
    bool var4;
    if ((!TCBManajer_InitGameData(self, var1))) {
        {
        (var4 = false);
        }
    } else {
        {
        (self->iObjNum = 0);
        if ((self->SortTable != NULL)) {
            {
            (self->SortTable = NULL);
            }
        }
        if ((self->ObjStock != NULL)) {
            {
            (self->ObjStock = NULL);
            }
        }
        J2C_UNUSED(0);
        /* J2C_REVIEW: try/catch aproximado */
        Thread_sleep(15LL);
        J2C_TODO("try/catch não traduzido", "Throwable");
        (self->SortTable = J2C_NEWARR(ObjReq *, 1200));
        (self->ObjStock = J2C_NEWARR(ObjReq *, 1200));
        int32_t var2;
        for ((var2 = 0); (var2 < 1200); (++var2)) {
            {
            (self->ObjStock[var2] = NULL);
            (self->ObjStock[var2] = ObjReq_new());
            }
        }
        (self->ObjStock[0]->next = self->ObjStock[(0 + 1)]);
        (self->ObjStock[0]->prev = NULL);
        for ((var2 = 0); (var2 < 13); (++var2)) {
            {
            (self->ObjStock[0]->lnk[var2] = NULL);
            }
        }
        int32_t var3;
        for ((var2 = (0 + 1)); (var2 < 1199); (++var2)) {
            {
            (self->ObjStock[var2]->next = self->ObjStock[(var2 + 1)]);
            (self->ObjStock[var2]->prev = self->ObjStock[(var2 - 1)]);
            for ((var3 = 0); (var3 < 13); (++var3)) {
                {
                (self->ObjStock[var2]->lnk[var3] = NULL);
                }
            }
            }
        }
        (self->ObjStock[var2]->next = NULL);
        (self->ObjStock[var2]->prev = self->ObjStock[(var2 - 1)]);
        for ((var3 = 0); (var3 < 13); (++var3)) {
            {
            (self->ObjStock[var2]->lnk[var3] = NULL);
            }
        }
        (self->ObjStockNext = self->ObjStock[0]);
        (self->pObjReqBuffer = NULL);
        for ((var2 = 0); (var2 < 31); (++var2)) {
            {
            (TCBManajer_CreatedAct[var2] = (-1));
            (TCBManajer_LoadFilter[var2] = 0);
            }
        }
        (TCBManajer_iTaskLoop = 0);
        (TCBManajer_iSkipFrame = 1);
        (TCBManajer_iSkipSpeed = TCBManajer_iSkipFrame);
        for ((var2 = 0); (var2 < 1170); (++var2)) {
            {
            (self->TCBList[var2] = NULL);
            (self->TCBList[var2] = TCB_new());
            }
        }
        (TCBManajer_tcbHead = self->TCBList[0]);
        (TCBManajer_tcbNow = self->TCBList[1]);
        (TCBManajer_tcbStock = self->TCBList[1]);
        for ((var2 = 1); (var2 < 1169); (++var2)) {
            {
            (self->TCBList[var2]->next = self->TCBList[(var2 + 1)]);
            }
        }
        (TCBManajer_tcbNow = NULL);
        for ((var2 = 0); (var2 < 33); (++var2)) {
            {
            (self->ChrGameData[var2] = PrivGameData_newGameDataInstance());
            }
        }
        (TCBManajer_iReqSENo = (-1));
        (TCBManajer_iPlayBGMNo = (-1));
        TCBManajer_InitSE(self, var1);
        /* Java: cria o array quando ainda não existe. A condição invertida
         * deixava stringTexture nulo e causava crash no primeiro DrawExec. */
        if ((self->stringTexture == NULL)) {
            {
            (self->stringTexture = J2C_NEWARR(StringTexture *, 2));
            (self->stringTexture[0] = StringTexture_new());
            (self->stringTexture[1] = StringTexture_new());
            }
        }
        TCBManajer__TaskMake(self, var1, 682, 8192);
        (TCBManajer_bPause = false);
        (TCBManajer_bDrawSkip = false);
        (TCBManajer_bDrawLoading = false);
        (TCBManajer__screeneffect[0] = 0);
        (TCBManajer__screeneffect[1] = 0);
        (TCBManajer__screeneffect[2] = 0);
        (TCBManajer__screenoffect_frame[0] = 0);
        (TCBManajer__screenoffect_frame[1] = 0);
        (TCBManajer__screenoffect_frame[2] = 0);
        (TCBManajer__screeneffect[3] = 100);
        (TCBManajer__screeneffect[4] = 100);
        (TCBManajer__screeneffect[5] = 100);
        (TCBManajer__screenoffect_frame[3] = 100);
        (TCBManajer__screenoffect_frame[4] = 100);
        (TCBManajer__screenoffect_frame[5] = 100);
        (TCBManajer_iBackXSize = 0);
        (TCBManajer_iNewsEnd = 0);
        (var4 = true);
        }
    }
    return var4;
    J2C_TODO("try/catch não traduzido", "Throwable");
}
