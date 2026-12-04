void TCBManajer_Game10(TCBManajer *self, GlobalWork * var1, int32_t var2) {
    int32_t var3;
    int32_t var4;
    int32_t var5;
    int32_t var6;
    int32_t var7;
    int32_t var8;
    int32_t var9;
    int32_t * var11;
    int32_t * var12;
    ObjReq * var13;
    int8_t var14;
    int8_t var15;
    TCB * var16;
    int16_t var17;
    int32_t var10002;
    int8_t var18;
    ObjReq * var21;
    int16_t var22;
    switch (var2) {
    case 0:
    case 427:
    case 430:
    case 445:
    case 455:
        break;
    case 428:
        (var2 = TCBManajer_tcbNow->_work[0]);
        TCBManajer__ActReq(self, var1);
        TCBManajer_ChrSePlay(self, var1, var2);
        break;
    case 429:
        (var13 = TCBManajer_objExec);
        (var13->wObjFlag |= 1);
        break;
    case 431:
        TCBManajer_PlayerTail(self, var1);
        (var13 = TCBManajer_objExec);
        (var13->wObjFlag |= 1);
        break;
    case 432:
        (var2 = TCBManajer_tcbNow->_work[0]);
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbNow->obj, 1, false);
        if ((TCBManajer_iPushTarget == 0)) {
            {
            (TCBManajer_iCameraLock = 0);
            }
        } else {
            {
            (TCBManajer_iCameraLock = 1);
            }
        }
        (var3 = TCBManajer_objExec->prio);
        (TCBManajer__cameraPrio = 3);
        TCBManajer__TKilx(self, var1, 13632, 13633);
        TCBManajer__TKilx(self, var1, 13588, 13589);
        (var16 = TCBManajer__TaskMake(self, var1, 974, (TCBManajer_iPushTarget + 13632)));
        (var16->_work[0] = TCBManajer_iPushTarget);
        (var16->_work[1] = (TCBManajer_tcbPlayer[TCBManajer_iPushTarget]->obj->wObjFlag & 16));
        (var16 = TCBManajer__TaskMake(self, var1, 965, (TCBManajer_iPushTarget + 13588)));
        (var16->_work[0] = 4);
        (var16->_work[3] = TCBManajer_PlayerXPos[TCBManajer_iPushTarget]);
        (var16->_work[4] = TCBManajer_PlayerYPos[TCBManajer_iPushTarget]);
        (var16->_work[5] = 0);
        TCBManajer__SetAct(self, var1, TCBManajer_objExec->acttype, 260);
        TCBManajer__SetObj(self, var1, var3);
        TCBManajer__ActReq(self, var1);
        TCBManajer_ChrSePlay(self, var1, var2);
        (TCBManajer_tcbNow->md = 434);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 433:
        (var2 = TCBManajer_tcbNow->_work[0]);
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbNow->obj, 1, false);
        if ((TCBManajer_iPushTarget == 0)) {
            {
            (TCBManajer_iCameraLock = 0);
            }
        } else {
            {
            (TCBManajer_iCameraLock = 1);
            }
        }
        (var2 = TCBManajer_objExec->prio);
        (TCBManajer__cameraPrio = 3);
        TCBManajer__TKilx(self, var1, 13632, 13633);
        TCBManajer__TKilx(self, var1, 13588, 13589);
        (var16 = TCBManajer__TaskMake(self, var1, 974, (TCBManajer_iPushTarget + 13632)));
        (var16->_work[0] = TCBManajer_iPushTarget);
        (var16->_work[1] = (TCBManajer_tcbPlayer[TCBManajer_iPushTarget]->obj->wObjFlag & 16));
        (var16 = TCBManajer__TaskMake(self, var1, 965, (TCBManajer_iPushTarget + 13588)));
        (var16->_work[0] = 4);
        (var16->_work[3] = TCBManajer_PlayerXPos[TCBManajer_iPushTarget]);
        (var16->_work[4] = TCBManajer_PlayerYPos[TCBManajer_iPushTarget]);
        (var16->_work[5] = 0);
        TCBManajer__SetAct(self, var1, TCBManajer_objExec->acttype, 260);
        TCBManajer__SetObj(self, var1, var2);
        TCBManajer__ActReq(self, var1);
        (TCBManajer_tcbNow->md = 434);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 434:
        (TCBManajer__cameraPrio = 3);
        TCBManajer__TLoop(self, var1, 120, 435);
        break;
    case 435:
        (TCBManajer__cameraPrio = 3);
        TCBManajer__TKilx(self, var1, 13632, 13633);
        (TCBManajer_tcbNow->md = 436);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 436:
        (var2 = TCBManajer_tcbNow->_work[0]);
        (TCBManajer__cameraPrio = 0);
        (TCBManajer_iCameraLock = (-1));
        TCBManajer__ActReq(self, var1);
        TCBManajer_ChrSePlay(self, var1, var2);
        TCBManajer_PlayerTail(self, var1);
        break;
    case 437:
        (var2 = TCBManajer_tcbNow->_work[0]);
        TCBManajer__SetAct(self, var1, TCBManajer_objExec->acttype, 260);
        TCBManajer__ActReq(self, var1);
        TCBManajer_ChrSePlay(self, var1, var2);
        (TCBManajer_iCameraLock = (-1));
        (TCBManajer_tcbNow->md = 438);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 438:
        (var2 = TCBManajer_tcbNow->_work[0]);
        TCBManajer__ActReq(self, var1);
        TCBManajer_ChrSePlay(self, var1, var2);
        break;
    case 439:
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbNow->obj, 1, false);
        TCBManajer__SetAct(self, var1, TCBManajer_objExec->acttype, 262);
        TCBManajer_PlayerTail(self, var1);
        (TCBManajer_tcbNow->md = 440);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 440:
        TCBManajer_PlayerTail(self, var1);
        if (((TCBManajer_objExec->wActFlag & 2) != 0)) {
            {
            (TCBManajer_tcbNow->md = 864);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 441:
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbNow->obj, 1, false);
        (TCBManajer_tcbNow->md = 869);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 442:
        (var2 = TCBManajer_tcbNow->_work[0]);
        (TCBManajer_tcbNow->md = 443);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 443:
        (var2 = TCBManajer_tcbNow->_work[0]);
        (TCBManajer_ThrowDamage[var2] = false);
        (TCBManajer_DamageType[var2] = 16);
        (TCBManajer_DamageIndex[var2] = 0);
        (TCBManajer_DamageTime[var2] = 0);
        (TCBManajer_DamageOldIndex[var2] = TCBManajer_DamageIndex[var2]);
        (TCBManajer_DamageOldType[var2] = TCBManajer_DamageType[var2]);
        (TCBManajer_tcbNow->md = 876);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 444:
        (var2 = TCBManajer_tcbNow->_work[0]);
        TCBManajer_PlayerTail(self, var1);
        bool var10;
        if ((!TCBManajer_PlayerAir[var2])) {
            {
            (var10 = true);
            }
        } else {
            {
            (var10 = false);
            }
        }
        TCBManajer_CommonNormal(self, var1, var10, true, true, true, true);
        (TCBManajer_tcbNow->md = 445);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 446:
        TCBManajer_PlayerTail(self, var1);
        break;
    case 447:
        (var2 = TCBManajer_tcbNow->_work[0]);
        TCBManajer__SetAct(self, var1, TCBManajer_objExec->acttype, 1);
        TCBManajer__ActReq(self, var1);
        (TCBManajer_iCameraLock = (-1));
        TCBManajer_CmdClear(self, var1, var2);
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbNow->obj, 1, false);
        TCBManajer_PlayerTail(self, var1);
        (TCBManajer_PlayerAir[var2] = false);
        (TCBManajer_PlayerYPos[var2] = 0);
        (TCBManajer_PlayerOldXPos[var2] = TCBManajer_PlayerXPos[var2]);
        (TCBManajer_tcbNow->md = 864);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 448:
        (var2 = TCBManajer_tcbNow->_work[0]);
        TCBManajer_PlayerTail(self, var1);
        if ((TCBManajer_PlayerYPos[var2] >= 15728640)) {
            {
            (TCBManajer_PlayerYPos[var2] = 15728640);
            TCBManajer_CmdClear(self, var1, var2);
            (TCBManajer_PlayerAir[var2] = TCBManajer_AirType[var2]);
            (TCBManajer_tcbNow->md = 864);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 449:
        (var3 = TCBManajer_tcbNow->_work[0]);
        (var2 = TCBManajer_objExec->prio);
        TCBManajer__SetAct(self, var1, TCBManajer_objExec->acttype, 335);
        TCBManajer__SetObj(self, var1, var2);
        TCBManajer__ActReq(self, var1);
        TCBManajer_ChrSePlay(self, var1, var3);
        (TCBManajer_tcbNow->md = 450);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 450:
        (var2 = TCBManajer_tcbNow->_work[0]);
        TCBManajer__ActReq(self, var1);
        TCBManajer_ChrSePlay(self, var1, var2);
        break;
    case 451:
        TCBManajer__SetAct(self, var1, 1, 0);
        TCBManajer__SetObj(self, var1, TCBManajer_tcbNow->_work[1]);
        TCBManajer_SpriteSet(self, TCBManajer_objExec, TCBManajer_tcbNow->_work[2]);
        TCBManajer__ActReq(self, var1);
        (TCBManajer_tcbNow->_work[10] = 0);
        (TCBManajer_objExec->x = (TCBManajer_tcbNow->_work[3] << 16));
        (TCBManajer_objExec->y = (TCBManajer_tcbNow->_work[4] << 16));
        (TCBManajer_tcbNow->md = 452);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 452:
        TCBManajer_SpriteRun(self, TCBManajer_objExec);
        if (TCBManajer_iEventBackScroll) {
            {
            (TCBManajer_tcbNow->_work[10] = ((TCBManajer_tcbNow->_work[5] + TCBManajer_tcbNow->_work[10]) % 512));
            if ((TCBManajer_tcbNow->_work[0] == 0)) {
                {
                (TCBManajer_objExec->x = ((TCBManajer_tcbNow->_work[3] + TCBManajer_tcbNow->_work[10]) << 16));
                }
            } else {
                {
                (TCBManajer_objExec->x = ((TCBManajer_tcbNow->_work[3] - TCBManajer_tcbNow->_work[10]) << 16));
                }
            }
            (TCBManajer_objExec->y = (TCBManajer_tcbNow->_work[4] << 16));
            }
        }
        break;
    case 453:
        (TCBManajer_iTimingStatus = 0);
        TCBManajer__SetAct(self, var1, 5, 311);
        TCBManajer__SetObj(self, var1, TCBManajer_tcbNow->_work[1]);
        TCBManajer__ActReq(self, var1);
        (TCBManajer_objExec->x = (TCBManajer_tcbNow->_work[2] << 16));
        (TCBManajer_objExec->y = (TCBManajer_tcbNow->_work[3] << 16));
        (TCBManajer_tcbNow->md = 454);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 454:
        if (((TCBManajer_TouchesXPos[0] != 0) && (TCBManajer_TouchesYPos[0] > 80))) {
            {
            (TCBManajer_tcbNow->md = 455);
            (TCBManajer_tcbNow->lp = 0);
            (TCBManajer_iReqSENo = 16);
            TCBManajer_PushSE(self, var1, 16);
            if (((TCBManajer_objExec->time > 0) && (TCBManajer_objExec->time < 8))) {
                {
                (TCBManajer_iTimingStatus = 1);
                }
            } else {
                {
                (TCBManajer_iTimingStatus = 2);
                }
            }
            }
        } else {
            {
            TCBManajer__ActReq(self, var1);
            }
        }
        break;
    case 456:
        /* J2C_REVIEW: try/catch aproximado */
        TCBManajer__TKilx(self, var1, 12625, 12644);
        (TCBManajer_iEventBackScroll = true);
        (TCBManajer_iMarkVisible = 1);
        (TCBManajer_bBackVisible = false);
        (TCBManajer_tcbPlayer[0]->md = 429);
        (TCBManajer_tcbPlayer[1]->md = 429);
        int16_t var23;
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (var2 = ((var1->iScreenScalWidth - 512) - var1->iScreenOffsetX));
            (var23 = (-512));
            }
        } else {
            {
            (var23 = 512);
            (var2 = (-var1->iScreenOffsetX));
            }
        }
        (var16 = TCBManajer__TaskMake(self, var1, 451, 12625));
        (var16->_work[0] = TCBManajer_tcbNow->_work[0]);
        (var16->_work[1] = 201);
        (var16->_work[2] = self->ChrGameData[1]->piGameData[((self->ChrGameData[1]->piGameDataPos[2] + (self->ChrGameData[1]->piGameDataXSize[2] * 0)) + 0)]);
        (var16->_work[3] = var2);
        (var16->_work[4] = TCBManajer_tcbNow->_work[3]);
        (var16->_work[5] = 24);
        (var16 = TCBManajer__TaskMake(self, var1, 451, 12625));
        (var16->_work[0] = TCBManajer_tcbNow->_work[0]);
        (var16->_work[1] = 201);
        (var16->_work[2] = self->ChrGameData[1]->piGameData[((self->ChrGameData[1]->piGameDataPos[2] + (self->ChrGameData[1]->piGameDataXSize[2] * 0)) + 0)]);
        (var16->_work[3] = (var2 + var23));
        (var16->_work[4] = TCBManajer_tcbNow->_work[3]);
        (var16->_work[5] = 24);
        (var16 = TCBManajer__TaskMake(self, var1, 451, 12625));
        (var16->_work[0] = TCBManajer_tcbNow->_work[0]);
        (var16->_work[1] = 201);
        (var16->_work[2] = self->ChrGameData[1]->piGameData[((self->ChrGameData[1]->piGameDataPos[2] + (self->ChrGameData[1]->piGameDataXSize[2] * 0)) + 0)]);
        (var16->_work[3] = ((var23 * 2) + var2));
        (var16->_work[4] = TCBManajer_tcbNow->_work[3]);
        (var16->_work[5] = 24);
        (var16 = TCBManajer__TaskMake(self, var1, 451, 12625));
        (var16->_work[0] = TCBManajer_tcbNow->_work[0]);
        (var16->_work[1] = 200);
        (var16->_work[2] = self->ChrGameData[1]->piGameData[((self->ChrGameData[1]->piGameDataPos[2] + (self->ChrGameData[1]->piGameDataXSize[2] * 0)) + 1)]);
        (var16->_work[3] = var2);
        (var16->_work[4] = 0);
        (var16->_work[5] = 12);
        (var16 = TCBManajer__TaskMake(self, var1, 451, 12625));
        (var16->_work[0] = TCBManajer_tcbNow->_work[0]);
        (var16->_work[1] = 200);
        (var16->_work[2] = self->ChrGameData[1]->piGameData[((self->ChrGameData[1]->piGameDataPos[2] + (self->ChrGameData[1]->piGameDataXSize[2] * 0)) + 1)]);
        (var16->_work[3] = (var2 + var23));
        (var16->_work[4] = 0);
        (var16->_work[5] = 12);
        (var16 = TCBManajer__TaskMake(self, var1, 451, 12625));
        (var16->_work[0] = TCBManajer_tcbNow->_work[0]);
        (var16->_work[1] = 200);
        (var16->_work[2] = self->ChrGameData[1]->piGameData[((self->ChrGameData[1]->piGameDataPos[2] + (self->ChrGameData[1]->piGameDataXSize[2] * 0)) + 1)]);
        (var16->_work[3] = ((var23 * 2) + var2));
        (var16->_work[4] = 0);
        (var16->_work[5] = 12);
        TCBManajer_CreatePanelSingle(self, var1, 12634, 5, 67, 201, 16, 480, 0);
        (TCBManajer_tcbPlayer[0]->md = 430);
        (TCBManajer_tcbPlayer[1]->md = 430);
        (TCBManajer_iEventStatus &= (-769));
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 296, 206, 0, 240, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 296, 206, 16, 240, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
            }
        }
        if ((((1000 > 500) && (TCBManajer_tcbNow->_work[20] > 0)) && (TCBManajer_Life[TCBManajer_tcbNow->_work[2]] > 0))) {
            {
            if ((TCBManajer_iPlayMode == 8)) {
                {
                if ((TCBManajer_tcbNow->_work[1] == TCBManajer_iPlayerNo)) {
                    {
                    TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 301, 210, 0, 0, 160);
                    TCBManajer_CreatePanelSingle(self, var1, 12627, 5, 310, 207, 0, 240, 160);
                    }
                }
                }
            } else {
                {
                if ((TCBManajer_tcbNow->_work[2] == 0)) {
                    {
                    TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 302, 210, 0, 0, 160);
                    }
                } else {
                    {
                    TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 301, 210, 0, 0, 160);
                    }
                }
                TCBManajer_CreatePanelSingle(self, var1, 12627, 5, 310, 207, 0, 240, 160);
                }
            }
            (TCBManajer_tcbNow->md = 458);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 457);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        break;
    case 457:
        if ((TCBManajer_tcbNow->_work[21] >= 4)) {
            {
            (TCBManajer_tcbNow->md = 492);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        } else {
            {
            TCBManajer__TLoop(self, var1, 60, 481);
            }
        }
        break;
    case 458:
        TCBManajer__TLoop(self, var1, 30, 459);
        break;
    case 459:
        TCBManajer__TKilx(self, var1, 12626, 12626);
        (TCBManajer_iTimingStatus = 0);
        if ((TCBManajer_iPlayMode == 8)) {
            {
            (TCBManajer_bEventValue[0][2] = 0);
            (TCBManajer_bEventValue[1][2] = 0);
            if ((TCBManajer_tcbNow->_work[1] == TCBManajer_iPlayerNo)) {
                {
                (var16 = TCBManajer__TaskMake(self, var1, 453, 12626));
                (var16->_work[1] = 206);
                (var16->_work[2] = 240);
                (var16->_work[3] = 160);
                (var16->_work[4] = TCBManajer_tcbNow->_work[1]);
                (TCBManajer__TaskMake(self, var1, 666, 12636)->_work[0] = 5);
                (var16 = TCBManajer__TaskMake(self, var1, 646, 12636));
                (var16->_work[2] = 300);
                (var16->_work[3] = 260);
                TCBManajer_CreatePanelSingle(self, var1, 12636, 5, 319, 12340, 0, 240, 270);
                TCBManajer_CreatePanelSingle(self, var1, 12628, 5, 313, 208, 0, 240, 160);
                }
            } else {
                {
                (TCBManajer_iPushTimer = 1);
                }
            }
            }
        } else {
            {
            (var16 = TCBManajer__TaskMake(self, var1, 453, 12626));
            (var16->_work[1] = 206);
            (var16->_work[2] = 240);
            (var16->_work[3] = 160);
            (var16->_work[4] = TCBManajer_iPlayerNo);
            (TCBManajer__TaskMake(self, var1, 666, 12636)->_work[0] = 5);
            (var16 = TCBManajer__TaskMake(self, var1, 646, 12636));
            (var16->_work[2] = 300);
            (var16->_work[3] = 260);
            TCBManajer_CreatePanelSingle(self, var1, 12636, 5, 319, 12340, 0, 240, 270);
            TCBManajer_CreatePanelSingle(self, var1, 12628, 5, 313, 208, 0, 240, 160);
            }
        }
        (TCBManajer_tcbNow->md = 460);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 460:
        (var2 = TCBManajer_iPlayerNo);
        if ((TCBManajer_iPlayMode == 8)) {
            {
            if ((TCBManajer_tcbNow->_work[1] == TCBManajer_iPlayerNo)) {
                {
                if (((TCBManajer_iTimingStatus != 0) || (TCBManajer_iPushTimer == 0))) {
                    {
                    if ((TCBManajer_iTimingStatus == 0)) {
                        {
                        (TCBManajer_iTimingStatus = 2);
                        }
                    }
                    (TCBManajer_tcbNow->md = 463);
                    (TCBManajer_tcbNow->lp = 0);
                    }
                }
                }
            } else {
                {
                (TCBManajer_bEventValue[(1 - var2)][2] = 0);
                (TCBManajer_iTimingStatus = 0);
                (TCBManajer_tcbNow->md = 464);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        } else if (((TCBManajer_iTimingStatus != 0) || (TCBManajer_iPushTimer == 0))) {
            {
            (TCBManajer_tcbNow->md = 461);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 461:
        TCBManajer__TLoop(self, var1, 5, 462);
        break;
    case 462:
        if ((TCBManajer_iTimingStatus == 1)) {
            {
            TCBManajer__TKilx(self, var1, 12636, 12637);
            (TCBManajer_tcbNow->md = 471);
            (TCBManajer_tcbNow->lp = 0);
            (TCBManajer_iReqSENo = 9);
            TCBManajer_PushSE(self, var1, 9);
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[20]--));
            }
        } else if (((TCBManajer_iTimingStatus == 2) || (TCBManajer_iPushTimer == 0))) {
            {
            TCBManajer__TKilx(self, var1, 12636, 12637);
            (TCBManajer_iReqSENo = 17);
            TCBManajer_PushSE(self, var1, 17);
            (TCBManajer_tcbNow->md = 468);
            (TCBManajer_tcbNow->lp = 0);
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[20]--));
            }
        }
        break;
    case 463:
        (TCBManajer_bEventValueBuf[2] = ((int8_t)((TCBManajer_iTimingStatus & 255))));
        (TCBManajer_tcbNow->md = 465);
        (TCBManajer_tcbNow->lp = 0);
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 464:
        (var2 = TCBManajer_iPlayerNo);
        (TCBManajer_iTimingStatus = TCBManajer_bEventValue[(1 - var2)][2]);
        if ((TCBManajer_iTimingStatus != 0)) {
            {
            (TCBManajer_tcbNow->md = 465);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        }
        break;
    case 465:
        (var2 = TCBManajer_iPlayerNo);
        if ((TCBManajer_iTimingStatus == 1)) {
            {
            TCBManajer__TKilx(self, var1, 12636, 12637);
            (var11 = TCBManajer_tcbNow->_work);
            (var10002 = (var11[20]--));
            (TCBManajer_tcbNow->md = 466);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else if ((TCBManajer_iTimingStatus == 2)) {
            {
            TCBManajer__TKilx(self, var1, 12636, 12637);
            (var11 = TCBManajer_tcbNow->_work);
            (var10002 = (var11[20]--));
            (TCBManajer_tcbNow->md = 467);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 466:
        (var2 = TCBManajer_iPlayerNo);
        (TCBManajer_bEventValueBuf[0] = 2);
        if (((TCBManajer_bEventValue[var2][0] == 2) && (TCBManajer_bEventValue[(1 - var2)][0] == 2))) {
            {
            (TCBManajer_iReqSENo = 9);
            TCBManajer_PushSE(self, var1, 9);
            (TCBManajer_tcbNow->md = 471);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 467:
        (var2 = TCBManajer_iPlayerNo);
        (TCBManajer_bEventValueBuf[0] = 2);
        if (((TCBManajer_bEventValue[var2][0] == 2) && (TCBManajer_bEventValue[(1 - var2)][0] == 2))) {
            {
            (TCBManajer_iReqSENo = 17);
            TCBManajer_PushSE(self, var1, 17);
            (TCBManajer_tcbNow->md = 468);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 468:
        TCBManajer__TKilx(self, var1, 12628, 12628);
        TCBManajer_CreatePanelSingle(self, var1, 12628, 5, 315, 207, 0, 240, 160);
        (TCBManajer_tcbNow->md = 469);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 469:
        TCBManajer__TLoop(self, var1, 40, 470);
        break;
    case 470:
        TCBManajer__TKilx(self, var1, 12626, 12628);
        if ((TCBManajer_iPlayMode == 8)) {
            {
            TCBManajer__TLoop(self, var1, 20, 509);
            }
        } else if ((TCBManajer_tcbNow->_work[2] == TCBManajer_iPlayerNo)) {
            {
            TCBManajer__TLoop(self, var1, 20, 475);
            }
        } else {
            {
            TCBManajer__TLoop(self, var1, 20, 509);
            }
        }
        break;
    case 471:
        TCBManajer__TKilx(self, var1, 12628, 12628);
        TCBManajer_CreatePanelSingle(self, var1, 12628, 5, 314, 207, 0, 240, 160);
        (TCBManajer_tcbNow->md = 472);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 472:
        TCBManajer__TLoop(self, var1, 40, 473);
        break;
    case 473:
        TCBManajer__TKilx(self, var1, 12626, 12628);
        (TCBManajer_tcbNow->md = 474);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 474:
        if ((TCBManajer_iPlayMode == 8)) {
            {
            TCBManajer__TLoop(self, var1, 20, 475);
            }
        } else if ((TCBManajer_tcbNow->_work[2] == TCBManajer_iPlayerNo)) {
            {
            TCBManajer__TLoop(self, var1, 20, 509);
            }
        } else {
            {
            TCBManajer__TLoop(self, var1, 20, 475);
            }
        }
        break;
    case 475:
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (TCBManajer_tcbNow->_work[1] + 3), 299, 204, 16, 480, 220));
            (TCBManajer_tcbEffect[2] = TCBManajer_CreatePanelSingle(self, var1, 12628, (TCBManajer_tcbNow->_work[1] + 3), 309, 205, 16, 2240, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[1] + 1));
            (TCBManajer_tcbEffect[2]->_work[20] = (TCBManajer_tcbNow->_work[1] + 1));
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (TCBManajer_tcbNow->_work[1] + 3), 299, 204, 0, 0, 220));
            (TCBManajer_tcbEffect[2] = TCBManajer_CreatePanelSingle(self, var1, 12628, (TCBManajer_tcbNow->_work[1] + 3), 309, 205, 0, (-1240), 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[1] + 1));
            (TCBManajer_tcbEffect[2]->_work[20] = (TCBManajer_tcbNow->_work[1] + 1));
            }
        }
        (TCBManajer_tcbNow->md = 476);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 476:
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_tcbEffect[2]->obj->x = (TCBManajer_tcbEffect[1]->obj->x - 3276800));
            }
        } else {
            {
            (TCBManajer_tcbEffect[2]->obj->x = (TCBManajer_tcbEffect[1]->obj->x + 3276800));
            }
        }
        (TCBManajer_tcbEffect[2]->obj->y = (TCBManajer_tcbEffect[1]->obj->y - 3276800));
        if (((TCBManajer_tcbEffect[1]->obj->wActFlag & 2) != 0)) {
            {
            (TCBManajer_tcbNow->md = 477);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 477:
        /* J2C_REVIEW: try/catch aproximado */
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        (var2 = (TCBManajer_tcbEffect[1]->obj->x >> 16));
        (var3 = (TCBManajer_tcbEffect[1]->obj->y >> 16));
        int16_t var19 = ((int16_t)((((self->ChrGameData[(TCBManajer_tcbNow->_work[1] + 3)]->piGameData[(((self->ChrGameData[(TCBManajer_tcbNow->_work[1] + 3)]->piGameDataPos[35] + (((TCBManajer_tcbNow->_work[21] + 2) * 2) * self->ChrGameData[(TCBManajer_tcbNow->_work[1] + 3)]->piGameDataXSize[35])) + 2) + 1)] << 8) & 0xff00) | self->ChrGameData[(TCBManajer_tcbNow->_work[1] + 3)]->piGameData[((self->ChrGameData[(TCBManajer_tcbNow->_work[1] + 3)]->piGameDataPos[35] + (((TCBManajer_tcbNow->_work[21] + 2) * 2) * self->ChrGameData[(TCBManajer_tcbNow->_work[1] + 3)]->piGameDataXSize[35])) + 2)])));
        TCBManajer_Voice(self, var1, 0, TCBManajer_tcbNow->_work[1], (TCBManajer_tcbNow->_work[21] + 3));
        (var11 = TCBManajer_tcbNow->_work);
        (var10002 = (var11[21]++));
        TCBManajer__TKilx(self, var1, 12628, 12628);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (TCBManajer_tcbNow->_work[1] + 3), var19, 204, 0, var2, var3));
            (TCBManajer_tcbEffect[1]->_work[20] = 0);
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (TCBManajer_tcbNow->_work[1] + 3), var19, 204, 16, var2, var3));
            (TCBManajer_tcbEffect[1]->_work[20] = 0);
            }
        }
        TCBManajer__TFlag(self, var1, 12628, 12628, 32768);
        (TCBManajer_tcbNow->_work[23] = 0);
        (TCBManajer_tcbNow->md = 478);
        (TCBManajer_tcbNow->lp = 0);
        J2C_TODO("try/catch não traduzido", "Throwable");
        break;
    case 478:
        (var5 = (TCBManajer_tcbEffect[1]->obj->x >> 16));
        (var6 = (TCBManajer_tcbEffect[1]->obj->y >> 16));
        if ((TCBManajer_tcbNow->_work[22] > 0)) {
            {
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[22]--));
            }
        } else {
            {
            (TCBManajer_EventHitStop = 0);
            for ((var2 = 0); (var2 < TCBManajer_tcbEffect[1]->obj->iHitNum); (++var2)) {
                {
                if ((TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] == 2)) {
                    {
                    (var4 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 1)]);
                    (var7 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 2)]);
                    (var3 = var4);
                    if (((TCBManajer_tcbEffect[1]->obj->wObjFlag & 16) != 0)) {
                        {
                        (var3 = (var4 * (-1)));
                        }
                    }
                    if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 50)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12628, 5, 0, 205, 0, (var5 + var3), (var6 + var7));
                        }
                    } else if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 100)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12628, 5, 1, 205, 0, (var5 + var3), (var6 + var7));
                        }
                    }
                    (TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] = (-1));
                    (TCBManajer_EventHitStop = 1);
                    (TCBManajer_tcbNow->_work[22] = 6);
                    (TCBManajer_iEventBackScroll = false);
                    TCBManajer__TKilx(self, var1, 12634, 12634);
                    (TCBManajer_iCameraLock = 5);
                    TCBManajer__TKilx(self, var1, 12629, 12629);
                    if ((TCBManajer_tcbNow->_work[0] == 0)) {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 333, 206, 16, 240, 220)->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                        }
                    } else {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 333, 206, 0, 240, 220)->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                        }
                    }
                    }
                }
                }
            }
            if (((TCBManajer_tcbEffect[1]->obj->wActFlag & 2) != 0)) {
                {
                TCBManajer_LIFE_DEC(self, var1, TCBManajer_tcbNow->_work[2], TCBManajer_EventDamage(self, var1, 2, TCBManajer_tcbNow->_work[1], TCBManajer_tcbNow->_work[2]));
                TCBManajer_AddScore(self, var1, TCBManajer_tcbNow->_work[1], ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[150] + (self->pGameData->piGameDataXSize[150] * 2)) + 0) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[150] + (self->pGameData->piGameDataXSize[150] * 2)) + 0)] & 255)))));
                (TCBManajer_tcbNow->_work[10] = 0);
                (TCBManajer_tcbNow->md = 479);
                (TCBManajer_tcbNow->lp = 0);
                TCBManajer__TKilx(self, var1, 12629, 12629);
                if ((TCBManajer_tcbNow->_work[0] == 0)) {
                    {
                    (TCBManajer_tcbEffect[0] = TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 296, 206, 16, 240, 220));
                    (TCBManajer_tcbEffect[0]->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                    }
                } else {
                    {
                    (TCBManajer_tcbEffect[0] = TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 296, 206, 0, 240, 220));
                    (TCBManajer_tcbEffect[0]->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                    }
                }
                }
            }
            }
        }
        break;
    case 479:
        if ((TCBManajer_tcbNow->_work[10] == 10)) {
            {
            }
        }
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (var21 = TCBManajer_tcbEffect[0]->obj);
            (var21->x += 1966080);
            }
        } else {
            {
            (var21 = TCBManajer_tcbEffect[0]->obj);
            (var21->x -= 1966080);
            }
        }
        (var11 = TCBManajer_tcbNow->_work);
        (var10002 = (var11[10]++));
        TCBManajer__TLoop(self, var1, 20, 480);
        break;
    case 480:
        (TCBManajer_iCameraLock = (-1));
        (TCBManajer_tcbNow->md = 456);
        (TCBManajer_tcbNow->lp = 0);
        (var12 = TCBManajer_tcbNow->_work);
        (var12[0] ^= 1);
        break;
    case 481:
        (TCBManajer_tcbNow->_work[10] = 0);
        (TCBManajer_tcbNow->md = 482);
        (TCBManajer_tcbNow->lp = 0);
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 482:
        TCBManajer__TKilx(self, var1, 12628, 12628);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            TCBManajer_CreatePanelSingle(self, var1, 12628, 2, 40, 207, 0, (TCBManajer_tcbNow->_work[10] - 200), 280);
            }
        } else {
            {
            TCBManajer_CreatePanelSingle(self, var1, 12628, 2, 40, 207, 0, (680 - TCBManajer_tcbNow->_work[10]), 280);
            }
        }
        (var12 = TCBManajer_tcbNow->_work);
        (var12[10] += 30);
        if ((TCBManajer_tcbNow->_work[10] >= 300)) {
            {
            (TCBManajer_tcbNow->_work[10] = 300);
            (TCBManajer_tcbNow->md = 483);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 483:
        (TCBManajer_iEventBackScroll = false);
        TCBManajer__TKilx(self, var1, 12628, 12628);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            TCBManajer_CreatePanelSingle(self, var1, 12628, 2, 41, 207, 0, (TCBManajer_tcbNow->_work[10] - 200), 280);
            }
        } else {
            {
            TCBManajer_CreatePanelSingle(self, var1, 12628, 2, 42, 207, 0, (680 - TCBManajer_tcbNow->_work[10]), 280);
            }
        }
        (TCBManajer_iReqSENo = 6);
        TCBManajer_PushSE(self, var1, 6);
        (TCBManajer_tcbNow->md = 484);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 484:
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (var21 = TCBManajer_tcbEffect[1]->obj);
            (var21->x -= 1966080);
            }
        } else {
            {
            (var21 = TCBManajer_tcbEffect[1]->obj);
            (var21->x += 1966080);
            }
        }
        TCBManajer__TLoop(self, var1, 40, 485);
        break;
    case 485:
        TCBManajer__TKilx(self, var1, 12625, 12644);
        (TCBManajer_bBackVisible = true);
        (TCBManajer_iBackXPos = ((TCBManajer_iBackXSize * 4) << 16));
        (TCBManajer_iBackYPos = 0);
        (TCBManajer_iBackMode = 0);
        (TCBManajer_iBackShake = 0);
        (TCBManajer_iBackShakeType = 0);
        (TCBManajer_iBackXAdd = 0);
        (TCBManajer_iBackXOffset = 0);
        (TCBManajer_iBackYOffset = 0);
        (TCBManajer_iBackXScroll = 0);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]] = (TCBManajer_iBackXPos + 26214400));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[2]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]]);
            (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[2]] = 9175040);
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos + 58982400));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[1]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]]);
            (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[1]] = 15728640);
            TCBManajer_CreatePanelSingle(self, var1, 12625, 2, 92, 207, 16, 480, 160);
            }
        } else {
            {
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]] = (TCBManajer_iBackXPos + 655360));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[2]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]]);
            (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[2]] = 9175040);
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos + 0));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[1]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]]);
            (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[1]] = 15728640);
            TCBManajer_CreatePanelSingle(self, var1, 12625, 2, 12, 207, 0, 0, 160);
            }
        }
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->md = 444);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->md = 444);
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj, 1, true);
        (TCBManajer_tcbNow->md = 486);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 486:
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj, 1, true);
        TCBManajer__TLoop(self, var1, 2, 487);
        break;
    case 487:
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->obj, 1, false);
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj, 1, true);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->md = 442);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->obj, 16, false);
            TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj, 16, true);
            }
        } else {
            {
            TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj, 16, false);
            TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->obj, 16, true);
            }
        }
        (TCBManajer_tcbNow->md = 489);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 488:
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj, 1, true);
        TCBManajer__TLoop(self, var1, 60, 489);
        break;
    case 489:
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_PlayerWarpXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]] + 3932160));
            }
        } else {
            {
            (TCBManajer_PlayerWarpXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]] - 3932160));
            }
        }
        (TCBManajer_PlayerWarpYPos[TCBManajer_tcbNow->_work[1]] = 15728640);
        (TCBManajer_PlayerAir[TCBManajer_tcbNow->_work[1]] = false);
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj, 1, true);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->md = 869);
        (TCBManajer_tcbNow->md = 490);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 490:
        TCBManajer__TLoop(self, var1, 12, 491);
        break;
    case 491:
        TCBManajer__TKilx(self, var1, 12624, 12644);
        (TCBManajer__cameraPrio = 0);
        (TCBManajer_iCameraLock = (-1));
        (TCBManajer_iMarkVisible = 0);
        (TCBManajer_iEventStatus = 0);
        TCBManajer__TKill(self, var1);
        break;
    case 492:
        TCBManajer__TKilx(self, var1, 12625, 12644);
        TCBManajer_CreatePanelSingle(self, var1, 12625, 5, 143, 200, 0, 0, 0);
        (var11 = TCBManajer_PlayerEventFlag);
        (var2 = TCBManajer_tcbNow->_work[1]);
        (var11[var2] |= 2048);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_tcbEffect[TCBManajer_tcbNow->_work[1]] = TCBManajer_CreatePanelSingle(self, var1, 12626, (TCBManajer_tcbNow->_work[1] + 3), 320, 201, 16, 200, 220));
            TCBManajer_CreatePanelSingle(self, var1, 12626, (TCBManajer_tcbNow->_work[1] + 3), 321, 201, 16, 200, 220);
            (var16 = TCBManajer__TaskMake(self, var1, 974, 12626));
            (var16->_work[0] = TCBManajer_tcbNow->_work[1]);
            (var16->_work[1] = 16);
            }
        } else {
            {
            (TCBManajer_tcbEffect[TCBManajer_tcbNow->_work[1]] = TCBManajer_CreatePanelSingle(self, var1, 12626, (TCBManajer_tcbNow->_work[1] + 3), 320, 201, 0, 280, 220));
            TCBManajer_CreatePanelSingle(self, var1, 12626, (TCBManajer_tcbNow->_work[1] + 3), 321, 201, 0, 280, 220);
            (var16 = TCBManajer__TaskMake(self, var1, 974, 12626));
            (var16->_work[0] = TCBManajer_tcbNow->_work[1]);
            (var16->_work[1] = 0);
            }
        }
        (TCBManajer_iCameraLock = 5);
        TCBManajer_Voice(self, var1, 0, TCBManajer_tcbNow->_work[1], 2);
        (TCBManajer_tcbNow->md = 493);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 493:
        if (((TCBManajer_tcbEffect[TCBManajer_tcbNow->_work[1]]->obj->wActFlag & 2) != 0)) {
            {
            (TCBManajer_tcbNow->md = 494);
            (TCBManajer_tcbNow->lp = 0);
            (TCBManajer_iCameraLock = 4);
            }
        }
        break;
    case 494:
        TCBManajer__TKilx(self, var1, 12626, 12644);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12626, (TCBManajer_tcbNow->_work[1] + 3), 322, 207, 16, 240, 160));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[1] + 1));
            TCBManajer_CreatePanelSingle(self, var1, 12627, (TCBManajer_tcbNow->_work[2] + 3), 296, 206, 0, 240, 220);
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12626, (TCBManajer_tcbNow->_work[1] + 3), 322, 207, 0, 240, 160));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[1] + 1));
            TCBManajer_CreatePanelSingle(self, var1, 12627, (TCBManajer_tcbNow->_work[2] + 3), 296, 206, 16, 240, 220);
            }
        }
        (TCBManajer_tcbNow->_work[23] = 0);
        (TCBManajer_tcbNow->md = 495);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 495:
        (var6 = (TCBManajer_tcbEffect[1]->obj->x >> 16));
        (var5 = (TCBManajer_tcbEffect[1]->obj->y >> 16));
        if ((TCBManajer_tcbNow->_work[22] > 0)) {
            {
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[22]--));
            }
        } else {
            {
            for ((var2 = 0); (var2 < TCBManajer_tcbEffect[1]->obj->iHitNum); (++var2)) {
                {
                if ((TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] == 2)) {
                    {
                    (var4 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 1)]);
                    (var7 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 2)]);
                    (var3 = var4);
                    if (((TCBManajer_tcbEffect[1]->obj->wObjFlag & 16) != 0)) {
                        {
                        (var3 = (var4 * (-1)));
                        }
                    }
                    if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 50)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12628, 5, 0, 205, 0, (var6 + var3), (var5 + var7));
                        }
                    } else if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 100)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12628, 5, 1, 205, 0, (var6 + var3), (var5 + var7));
                        }
                    }
                    (TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] = (-1));
                    (TCBManajer_tcbNow->_work[22] = 6);
                    if ((TCBManajer_tcbNow->_work[23] == 0)) {
                        {
                        (TCBManajer_tcbNow->_work[23] = 1);
                        TCBManajer_LIFE_DEC(self, var1, TCBManajer_tcbNow->_work[2], TCBManajer_EventDamage(self, var1, 6, TCBManajer_tcbNow->_work[1], TCBManajer_tcbNow->_work[2]));
                        }
                    }
                    TCBManajer__TKilx(self, var1, 12627, 12627);
                    if ((TCBManajer_tcbNow->_work[0] == 0)) {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, 12627, (TCBManajer_tcbNow->_work[2] + 3), 333, 206, 0, 240, 220)->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                        }
                    } else {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, 12627, (TCBManajer_tcbNow->_work[2] + 3), 333, 206, 16, 240, 220)->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                        }
                    }
                    }
                }
                }
            }
            if (((TCBManajer_tcbEffect[1]->obj->wActFlag & 2) != 0)) {
                {
                (TCBManajer_tcbNow->md = 496);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 496:
        /* J2C_REVIEW: try/catch aproximado */
        TCBManajer_CreateWipeInOut(self, var1, 1);
        (TCBManajer_iFadeR = 255);
        (TCBManajer_iFadeG = 255);
        (TCBManajer_iFadeB = 255);
        if ((self->ChrGameData[((TCBManajer_tcbNow->_work[1] + 0) + 3)]->piGameData[((self->ChrGameData[((TCBManajer_tcbNow->_work[1] + 0) + 3)]->piGameDataPos[34] + (self->ChrGameData[((TCBManajer_tcbNow->_work[1] + 0) + 3)]->piGameDataXSize[34] * 1)) + 0)] != 0)) {
            {
            (TCBManajer_tcbNow->md = 500);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 497);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        break;
    case 497:
        if (((TCBManajer_iFade == 255) || (TCBManajer_iFade == 0))) {
            {
            TCBManajer__TKilx(self, var1, 12625, 12627);
            TCBManajer_CreatePanelSingle(self, var1, 12625, 5, 147, 201, 0, 0, 0);
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12625, (TCBManajer_tcbNow->_work[1] + 3), 280, 202, 0, 0, 0));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[1] + 1));
            TCBManajer_CreateWipeInOut(self, var1, 2);
            (TCBManajer_iFadeR = 255);
            (TCBManajer_iFadeG = 255);
            (TCBManajer_iFadeB = 255);
            (TCBManajer_tcbNow->md = 498);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 498:
        TCBManajer__TLoop(self, var1, 90, 499);
        break;
    case 499:
        TCBManajer_CreateWipeInOut(self, var1, 1);
        (TCBManajer_iFadeR = 255);
        (TCBManajer_iFadeG = 255);
        (TCBManajer_iFadeB = 255);
        (TCBManajer_tcbNow->md = 501);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 500:
        if (((TCBManajer_iFade == 255) || (TCBManajer_iFade == 0))) {
            {
            (TCBManajer_tcbNow->md = 502);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        }
        break;
    case 501:
        (TCBManajer_iFade = 254);
        (TCBManajer_tcbNow->md = 502);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 502:
        (TCBManajer_bBackVisible = true);
        TCBManajer__TKilx(self, var1, 12625, 12644);
        (TCBManajer_iBackXPos = ((TCBManajer_iBackXSize * 4) << 16));
        (TCBManajer_iBackYPos = 0);
        (TCBManajer_iBackMode = 0);
        (TCBManajer_iBackShake = 0);
        (TCBManajer_iBackShakeType = 0);
        (TCBManajer_iBackXAdd = 0);
        (TCBManajer_iBackXOffset = 0);
        (TCBManajer_iBackYOffset = 0);
        (TCBManajer_iBackXScroll = 0);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]] = (TCBManajer_iBackXPos + 26214400));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[2]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]]);
            (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[2]] = 9175040);
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos + 58982400));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[1]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]]);
            (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[1]] = 15728640);
            TCBManajer_CreatePanelSingle(self, var1, 12625, 2, 92, 207, 16, 480, 160);
            }
        } else {
            {
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]] = (TCBManajer_iBackXPos + 655360));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[2]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]]);
            (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[2]] = 9175040);
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos - 13107200));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[1]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]]);
            (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[1]] = 15728640);
            TCBManajer_CreatePanelSingle(self, var1, 12625, 2, 12, 207, 0, 0, 160);
            }
        }
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->md = 444);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->md = 444);
        TCBManajer_AddScore(self, var1, TCBManajer_tcbNow->_work[1], ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[150] + (self->pGameData->piGameDataXSize[150] * 4)) + 0) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[150] + (self->pGameData->piGameDataXSize[150] * 4)) + 0)] & 255)))));
        (TCBManajer_iFade = 254);
        TCBManajer_CreateWipeInOut(self, var1, 2);
        (TCBManajer_iFadeR = 255);
        (TCBManajer_iFadeG = 255);
        (TCBManajer_iFadeB = 255);
        (TCBManajer_tcbNow->md = 503);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 503:
        (var21 = TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj);
        (var21->wObjFlag |= 1);
        TCBManajer__TLoop(self, var1, 2, 504);
        break;
    case 504:
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->obj, 1, false);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->md = 442);
        (TCBManajer_iReqSENo = 6);
        TCBManajer_PushSE(self, var1, 6);
        (TCBManajer_tcbNow->md = 505);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 505:
        (var21 = TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj);
        (var21->wObjFlag |= 1);
        if (((TCBManajer_iFade == 255) || (TCBManajer_iFade == 0))) {
            {
            TCBManajer__TLoop(self, var1, 8, 506);
            }
        }
        break;
    case 506:
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_PlayerWarpXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos + 19660800));
            }
        } else {
            {
            (TCBManajer_PlayerWarpXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos + 11796480));
            }
        }
        (TCBManajer_iFade = 0);
        (TCBManajer_iFadeR = 0);
        (TCBManajer_iFadeG = 0);
        (TCBManajer_iFadeB = 0);
        (TCBManajer_PlayerWarpYPos[TCBManajer_tcbNow->_work[1]] = 15728640);
        (TCBManajer_PlayerAir[TCBManajer_tcbNow->_work[1]] = false);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->md = 869);
        (var13 = TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj);
        (var13->wObjFlag |= 1);
        (TCBManajer_tcbNow->md = 507);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 507:
        (var21 = TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj);
        (var21->wObjFlag |= 1);
        TCBManajer__TLoop(self, var1, 12, 508);
        break;
    case 508:
        TCBManajer__TKilx(self, var1, 12624, 12644);
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj, 1, false);
        (TCBManajer__cameraPrio = 0);
        (TCBManajer_iCameraLock = (-1));
        (TCBManajer_PlayerAir[TCBManajer_tcbNow->_work[1]] = false);
        (TCBManajer_iMarkVisible = 0);
        (TCBManajer_iEventStatus = 0);
        TCBManajer__TKill(self, var1);
        break;
    case 509:
        TCBManajer__TKilx(self, var1, 12629, 12629);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 303, 204, 0, 240, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
            TCBManajer_CreatePanelSingle(self, var1, 12629, 2, 91, 205, 0, 240, 220);
            (TCBManajer_tcbEffect[2] = TCBManajer_CreatePanelSingle(self, var1, 12628, 2, 40, 204, 0, (-200), 280));
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 303, 204, 16, 240, 220));
            TCBManajer_CreatePanelSingle(self, var1, 12629, 2, 94, 205, 16, 240, 220);
            (TCBManajer_tcbEffect[2] = TCBManajer_CreatePanelSingle(self, var1, 12628, 2, 40, 204, 0, 680, 280));
            }
        }
        (TCBManajer_tcbNow->md = 510);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 510:
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (var21 = TCBManajer_tcbEffect[2]->obj);
            (var21->x += 2424832);
            }
        } else {
            {
            (var21 = TCBManajer_tcbEffect[2]->obj);
            (var21->x -= 2424832);
            }
        }
        TCBManajer__TLoop(self, var1, 8, 511);
        break;
    case 511:
        (TCBManajer_iEventBackScroll = false);
        TCBManajer__TKilx(self, var1, 12634, 12634);
        TCBManajer_Voice(self, var1, 0, TCBManajer_tcbNow->_work[2], 7);
        (TCBManajer_tcbNow->md = 512);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 512:
        TCBManajer__TLoop(self, var1, 10, 513);
        break;
    case 513:
        (var2 = (TCBManajer_tcbEffect[1]->obj->x >> 16));
        TCBManajer__TKilx(self, var1, 12629, 12629);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 305, 204, 0, var2, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
            TCBManajer_CreatePanelSingle(self, var1, 12629, 2, 19, 207, 0, var2, 220);
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12629, (TCBManajer_tcbNow->_work[2] + 3), 305, 204, 16, var2, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
            TCBManajer_CreatePanelSingle(self, var1, 12629, 2, 99, 207, 16, var2, 220);
            }
        }
        (TCBManajer_tcbNow->md = 514);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 514:
        TCBManajer__TLoop(self, var1, 25, 515);
        break;
    case 515:
        (TCBManajer_iBackXPos = ((TCBManajer_iBackXSize * 4) << 16));
        (TCBManajer_iBackYPos = 0);
        (TCBManajer_iBackMode = 0);
        (TCBManajer_iBackShake = 0);
        (TCBManajer_iBackShakeType = 0);
        (TCBManajer_iBackXAdd = 0);
        (TCBManajer_iBackXOffset = 0);
        (TCBManajer_iBackYOffset = 0);
        (TCBManajer_iBackXScroll = 0);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]] = (TCBManajer_iBackXPos - 9830400));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[2]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]]);
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos + 19660800));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[1]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]]);
            }
        } else {
            {
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]] = (TCBManajer_iBackXPos + 19660800));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[2]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[2]]);
            (TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos - 9830400));
            (TCBManajer_PlayerOldXPos[TCBManajer_tcbNow->_work[1]] = TCBManajer_PlayerXPos[TCBManajer_tcbNow->_work[1]]);
            }
        }
        (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[1]] = 15728640);
        (TCBManajer_PlayerYPos[TCBManajer_tcbNow->_work[2]] = 15728640);
        (TCBManajer_PlayerAir[TCBManajer_tcbNow->_work[1]] = false);
        (TCBManajer_PlayerAir[TCBManajer_tcbNow->_work[2]] = false);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->md = 444);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->md = 444);
        (TCBManajer_tcbNow->md = 516);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 516:
        (var13 = TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj);
        (var13->wObjFlag |= 1);
        (var13 = TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->obj);
        (var13->wObjFlag |= 1);
        if ((TCBManajer_tcbNow->_work[0] == 0)) {
            {
            (TCBManajer_PlayerWarpXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos + 19660800));
            (TCBManajer_PlayerWarpXPos[TCBManajer_tcbNow->_work[2]] = (TCBManajer_iBackXPos + 9830400));
            }
        } else {
            {
            (TCBManajer_PlayerWarpXPos[TCBManajer_tcbNow->_work[1]] = (TCBManajer_iBackXPos + 9830400));
            (TCBManajer_PlayerWarpXPos[TCBManajer_tcbNow->_work[2]] = (TCBManajer_iBackXPos + 19660800));
            }
        }
        (TCBManajer_PlayerWarpYPos[TCBManajer_tcbNow->_work[1]] = 15728640);
        (TCBManajer_PlayerWarpYPos[TCBManajer_tcbNow->_work[2]] = 15728640);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->md = 869);
        (TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->md = 869);
        (TCBManajer_tcbNow->md = 517);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 517:
        TCBManajer__TLoop(self, var1, 10, 518);
        break;
    case 518:
        (TCBManajer__cameraPrio = 0);
        (TCBManajer_iCameraLock = (-1));
        (TCBManajer_bBackVisible = true);
        TCBManajer__TKilx(self, var1, 12624, 12644);
        (TCBManajer_iMarkVisible = 0);
        (TCBManajer_iEventStatus = 0);
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[1]]->obj, 1, false);
        TCBManajer__SetObjFlag(self, var1, TCBManajer_tcbPlayer[TCBManajer_tcbNow->_work[2]]->obj, 1, false);
        TCBManajer__TKill(self, var1);
        break;
    case 519:
        (var3 = TCBManajer_iPlayerNo);
        (var2 = (1 - TCBManajer_iPlayerNo));
        if ((((TCBManajer_iEventStatus & 1) == 0) || ((TCBManajer_iEventStatus & 512) != 0))) {
            {
            if (((TCBManajer_iEventStatus & 1280) != 0)) {
                {
                (TCBManajer_iEventStatus &= (-513));
                }
            } else if (((TCBManajer_tcbPlayer[0]->obj != NULL) && (TCBManajer_tcbPlayer[1]->obj != NULL))) {
                {
                if ((TCBManajer_RushCheck(self, var1) && (TCBManajer_iTimer > 0))) {
                    {
                    if ((((TCBManajer_iEventStatus & 512) != 0) || ((TCBManajer_iEventStatus & 2) != 0))) {
                        {
                        TCBManajer__TKilx(self, var1, 12624, 12644);
                        TCBManajer__TKilx(self, var1, 13632, 13689);
                        TCBManajer_CmdClear(self, var1, 0);
                        TCBManajer_CmdClear(self, var1, 1);
                        if ((TCBManajer_tcbPlayer[var3]->obj->x < TCBManajer_tcbPlayer[var2]->obj->x)) {
                            {
                            (TCBManajer_tcbNow->_work[10] = var3);
                            (TCBManajer_tcbNow->_work[11] = var2);
                            }
                        } else {
                            {
                            (TCBManajer_tcbNow->_work[10] = var2);
                            (TCBManajer_tcbNow->_work[11] = var3);
                            }
                        }
                        (TCBManajer_tcbNow->_work[13] = var3);
                        (TCBManajer_tcbNow->_work[14] = var2);
                        (TCBManajer_iMarkVisible = 1);
                        TCBManajer_CreatePanelSingle(self, var1, 12624, 2, 11, 204, (TCBManajer_tcbPlayer[var3]->obj->wObjFlag & 16), (TCBManajer_tcbPlayer[var3]->obj->x >> 16), (TCBManajer_tcbPlayer[var3]->obj->y >> 16));
                        TCBManajer_CreatePanelSingle(self, var1, 12624, 2, 11, 204, (TCBManajer_tcbPlayer[var2]->obj->wObjFlag & 16), (TCBManajer_tcbPlayer[var2]->obj->x >> 16), (TCBManajer_tcbPlayer[var2]->obj->y >> 16));
                        if (((TCBManajer_iEventStatus & 2) != 0)) {
                            {
                            (TCBManajer_tcbPlayer[var3]->md = 430);
                            (TCBManajer_tcbPlayer[var2]->md = 449);
                            TCBManajer_CreatePanelSingle(self, var1, 12624, 5, 3, 204, 0, (((TCBManajer_tcbPlayer[var3]->obj->x + TCBManajer_tcbPlayer[var2]->obj->x) / 2) >> 16), (((TCBManajer_tcbPlayer[var3]->obj->y + TCBManajer_tcbPlayer[var2]->obj->y) / 2) >> 16));
                            }
                        } else {
                            {
                            (TCBManajer_tcbPlayer[var3]->md = 430);
                            (TCBManajer_tcbPlayer[var2]->md = 430);
                            }
                        }
                        if (((TCBManajer_PlayerCardCount[var3] <= 0) && (TCBManajer_PlayerCardCount[var2] <= 0))) {
                            {
                            (TCBManajer_tcbNow->md = 520);
                            (TCBManajer_tcbNow->lp = 0);
                            }
                        } else if ((((TCBManajer_isMission(self, var1) == 0) && ((TCBManajer_iStage == 1) || (TCBManajer_iStage == 2))) && (TCBManajer_iPlayMode != 8))) {
                            {
                            if ((TCBManajer_iStage == 1)) {
                                {
                                (TCBManajer_tcbNow->md = 520);
                                (TCBManajer_tcbNow->lp = 0);
                                }
                            } else if ((TCBManajer_iStage == 2)) {
                                {
                                (TCBManajer_tcbNow->md = 551);
                                (TCBManajer_tcbNow->lp = 0);
                                }
                            }
                            }
                        } else {
                            {
                            if ((TCBManajer_iRushType == 0)) {
                                {
                                (TCBManajer_tcbNow->md = 520);
                                (TCBManajer_tcbNow->lp = 0);
                                }
                            } else {
                                {
                                (TCBManajer_tcbNow->md = 551);
                                (TCBManajer_tcbNow->lp = 0);
                                }
                            }
                            (TCBManajer_iRushType ^= 1);
                            }
                        }
                        (TCBManajer_iEventStatus &= (-3));
                        }
                    }
                    }
                } else {
                    {
                    (TCBManajer_iEventStatus &= (-514));
                    }
                }
                }
            }
            }
        }
        break;
    case 520:
        TCBManajer_CreatePanelSingle(self, var1, 12624, 5, 9, 200, 0, 0, 0);
        (TCBManajer_tcbNow->md = 521);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 521:
        TCBManajer__TLoop(self, var1, 40, 522);
        break;
    case 522:
        (var3 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        (TCBManajer_tcbPlayer[var3]->md = 429);
        (TCBManajer_tcbPlayer[(1 - var2)]->md = 429);
        (TCBManajer_tcbNow->md = 524);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 523:
        TCBManajer__TLoop(self, var1, 30, 524);
        break;
    case 524:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        TCBManajer__TKilx(self, var1, 12624, 12644);
        TCBManajer__TKilx(self, var1, 13632, 13689);
        (TCBManajer_bBackVisible = false);
        (TCBManajer__cameraPrio = 2);
        TCBManajer_CreatePanelSingle(self, var1, 12624, 5, 290, 200, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 276, 12288, 0, 0, 150);
        TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 277, 12288, 0, 0, 200);
        (TCBManajer_iCameraLock = 3);
        (TCBManajer_tcbEffect[0] = TCBManajer_CreatePanelSingle(self, var1, 12627, (TCBManajer_tcbNow->_work[10] + 3), 90, 205, 0, 200, 420));
        (TCBManajer_tcbEffect[0]->_work[20] = (TCBManajer_tcbNow->_work[10] + 1));
        (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (TCBManajer_tcbNow->_work[11] + 3), 91, 205, 16, 280, 420));
        (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[11] + 1));
        (TCBManajer_tcbEffect[2] = TCBManajer_CreatePanelSingle(self, var1, 12625, 5, 300, 206, 0, 240, 400));
        (TCBManajer_tcbNow->_work[0] = 0);
        (TCBManajer_tcbNow->md = 525);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 525:
        if ((TCBManajer_tcbNow->_work[0] >= 100)) {
            {
            TCBManajer__TKilx(self, var1, 12626, 12626);
            (TCBManajer_iPushCounter[0] = 0);
            (TCBManajer_iPushCounter[1] = 0);
            if ((TCBManajer_iPlayMode == 8)) {
                {
                (TCBManajer_tcbNow->md = 526);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                (TCBManajer_tcbNow->md = 527);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        } else {
            {
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[0]++));
            (TCBManajer_tcbEffect[0]->obj->y -= 131072);
            (TCBManajer_tcbEffect[1]->obj->y -= 131072);
            (TCBManajer_tcbEffect[2]->obj->y -= 131072);
            }
        }
        break;
    case 526:
        (var2 = TCBManajer_iPlayerNo);
        (var3 = TCBManajer_iPlayerNo);
        (TCBManajer_bEventValueBuf[0] = 2);
        if (((TCBManajer_bEventValue[var2][0] == 2) && (TCBManajer_bEventValue[(1 - var3)][0] == 2))) {
            {
            (TCBManajer_tcbNow->md = 527);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 527:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        (var16 = TCBManajer__TaskMake(self, var1, 616, 13632));
        (var16->_work[2] = (-20));
        (var16->_work[3] = 80);
        (var16->_work[4] = TCBManajer_tcbNow->_work[10]);
        (TCBManajer_bEventValueBuf[0] = 0);
        if ((TCBManajer_iPlayMode != 8)) {
            {
            TCBManajer__TaskMake(self, var1, 618, 13632);
            }
        }
        (var16 = TCBManajer__TaskMake(self, var1, 620, 13634));
        (var16->_work[0] = 0);
        (var16->_work[1] = TCBManajer_iPlayerNo);
        (TCBManajer__TaskMake(self, var1, 666, 12628)->_work[0] = 6);
        (var16 = TCBManajer__TaskMake(self, var1, 646, 12632));
        (var16->_work[2] = 240);
        (var16->_work[3] = 260);
        TCBManajer_CreatePanelSingle(self, var1, 13652, 5, 319, 12340, 0, 180, 270);
        (TCBManajer_tcbNow->md = 528);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 528:
        (var3 = TCBManajer_iPlayerNo);
        (var2 = (1 - TCBManajer_iPlayerNo));
        if ((TCBManajer_iPlayMode == 8)) {
            {
            (TCBManajer_bEventValueBuf[2] = ((int8_t)(TCBManajer_iPushCounter[var3])));
            if ((TCBManajer_bEventValue[var2][2] != 0)) {
                {
                (TCBManajer_iPushCounter[var2] = TCBManajer_bEventValue[var2][2]);
                }
            }
            }
        }
        if ((TCBManajer_iPushTimer == 0)) {
            {
            TCBManajer__TKilx(self, var1, 13632, 13689);
            TCBManajer__TKilx(self, var1, 12632, 12632);
            TCBManajer_CreateValueObjectB(self, var1, 12626, (-20), 80, TCBManajer_iPushCounter[0], 3, 28, 280, 12296, 0, 5, 0);
            TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 259, 12338, 0, 70, 80);
            TCBManajer_CreateValueObjectB(self, var1, 12626, 336, 80, TCBManajer_iPushCounter[1], 3, 28, 280, 12296, 0, 5, 0);
            TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 259, 12338, 0, 426, 80);
            if ((TCBManajer_iPlayMode == 8)) {
                {
                (TCBManajer_tcbNow->md = 529);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                (TCBManajer_tcbNow->md = 531);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 529:
        (var3 = TCBManajer_iPlayerNo);
        (var2 = (1 - TCBManajer_iPlayerNo));
        (TCBManajer_bEventValueBuf[2] = ((int8_t)(TCBManajer_iPushCounter[var3])));
        if ((TCBManajer_bEventValue[var2][2] != 0)) {
            {
            (TCBManajer_iPushCounter[var2] = TCBManajer_bEventValue[var2][2]);
            }
        }
        TCBManajer__TLoop(self, var1, 3, 530);
        break;
    case 530:
        (var2 = TCBManajer_iPlayerNo);
        (var3 = TCBManajer_iPlayerNo);
        (TCBManajer_bEventValueBuf[0] = 2);
        if (((TCBManajer_bEventValue[var2][0] == 2) && (TCBManajer_bEventValue[(1 - var3)][0] == 2))) {
            {
            (TCBManajer_tcbNow->md = 531);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 531:
        (var3 = TCBManajer_iPlayerNo);
        (var2 = (1 - TCBManajer_iPlayerNo));
        if ((TCBManajer_iPushCounter[var3] == TCBManajer_iPushCounter[var2])) {
            {
            TCBManajer__TKilx(self, var1, 12632, 12644);
            (TCBManajer_tcbNow->md = 590);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        } else {
            {
            if ((TCBManajer_iPushCounter[var3] > TCBManajer_iPushCounter[var2])) {
                {
                (TCBManajer_tcbNow->_work[13] = var3);
                (TCBManajer_tcbNow->_work[14] = var2);
                (var11 = TCBManajer_PlayerEventFlag);
                (var11[var3] |= 512);
                (var11 = TCBManajer_PlayerEventFlag);
                (var11[var2] |= 2);
                }
            } else {
                {
                (TCBManajer_tcbNow->_work[13] = var2);
                (TCBManajer_tcbNow->_work[14] = var3);
                (var11 = TCBManajer_PlayerEventFlag);
                (var11[var2] |= 512);
                (var11 = TCBManajer_PlayerEventFlag);
                (var11[var3] |= 2);
                }
            }
            TCBManajer__TKilx(self, var1, 12632, 12644);
            if ((TCBManajer_tcbNow->_work[13] == TCBManajer_iPlayerNo)) {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 272, 12338, 0, 220, 160);
                }
            }
            (TCBManajer_tcbNow->md = 532);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 532:
        TCBManajer__TLoop(self, var1, 90, 533);
        break;
    case 533:
        (var2 = TCBManajer_tcbNow->_work[13]);
        (var4 = TCBManajer_tcbNow->_work[14]);
        (var3 = TCBManajer_Life[var4]);
        (var4 = TCBManajer_EventDamage(self, var1, 1, var2, var4));
        TCBManajer__TKilx(self, var1, 12625, 12625);
        if ((TCBManajer_tcbNow->_work[10] == var2)) {
            {
            TCBManajer__TKilx(self, var1, 12627, 12627);
            }
        } else {
            {
            TCBManajer__TKilx(self, var1, 12628, 12628);
            }
        }
        if (((TCBManajer_GetCardAddAtack(self, var1, var2) > 0) && ((var3 - var4) > 0))) {
            {
            (TCBManajer_tcbNow->md = 544);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 534);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 534:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12627, (var3 + 3), 282, 205, 0, 200, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[13] + 1));
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 282, 205, 16, 280, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[13] + 1));
            }
        }
        (TCBManajer_tcbNow->_work[22] = 0);
        (TCBManajer_tcbNow->md = 535);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 535:
        (var5 = TCBManajer_tcbNow->_work[13]);
        (var7 = TCBManajer_tcbNow->_work[14]);
        (var6 = (TCBManajer_tcbEffect[1]->obj->x >> 16));
        (var8 = (TCBManajer_tcbEffect[1]->obj->y >> 16));
        if ((TCBManajer_tcbNow->_work[22] > 0)) {
            {
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[22]--));
            }
        } else {
            {
            (TCBManajer_EventHitStop = 0);
            for ((var2 = 0); (var2 < TCBManajer_tcbEffect[1]->obj->iHitNum); (++var2)) {
                {
                if ((TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] == 2)) {
                    {
                    (var4 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 1)]);
                    (var9 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 2)]);
                    (var3 = var4);
                    if (((TCBManajer_tcbEffect[1]->obj->wObjFlag & 16) != 0)) {
                        {
                        (var3 = (var4 * (-1)));
                        }
                    }
                    if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 50)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 0, 205, 0, (var6 + var3), (var8 + var9));
                        }
                    } else if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 100)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 1, 205, 0, (var6 + var3), (var8 + var9));
                        }
                    }
                    (TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] = (-1));
                    (TCBManajer_EventHitStop = 1);
                    (TCBManajer_tcbNow->_work[22] = 6);
                    (TCBManajer_iEventBackScroll = false);
                    TCBManajer__TKilx(self, var1, 12634, 12634);
                    (TCBManajer_iCameraLock = 5);
                    if ((TCBManajer_tcbNow->_work[10] == var5)) {
                        {
                        (var17 = 12628);
                        }
                    } else {
                        {
                        (var17 = 12627);
                        }
                    }
                    TCBManajer__TKilx(self, var1, var17, var17);
                    if ((TCBManajer_tcbNow->_work[0] == 0)) {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, var17, (var7 + 3), 333, 206, 16, 240, 220)->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                        }
                    } else {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, var17, (var7 + 3), 333, 206, 0, 240, 220)->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                        }
                    }
                    }
                }
                }
            }
            if (((TCBManajer_tcbEffect[1]->obj->wActFlag & 2) != 0)) {
                {
                (TCBManajer_tcbNow->md = 536);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 536:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var4 = TCBManajer_tcbNow->_work[14]);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (var22 = 12628);
            }
        } else {
            {
            (var22 = 12627);
            }
        }
        TCBManajer__TKilx(self, var1, var22, var22);
        TCBManajer__TKilx(self, var1, 12629, 12629);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (TCBManajer_CreatePanelSingle(self, var1, var22, (var4 + 3), 286, 205, 16, 280, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        } else {
            {
            (TCBManajer_CreatePanelSingle(self, var1, var22, (var4 + 3), 286, 205, 0, 200, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        }
        (TCBManajer_tcbNow->md = 537);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 537:
        TCBManajer__TLoop(self, var1, 50, 538);
        break;
    case 538:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iCameraLock = 4);
        (TCBManajer_PlayerAir[var2] = true);
        (TCBManajer_PlayerYPos[var2] = 0);
        TCBManajer_LIFE_DEC(self, var1, var2, TCBManajer_EventDamage(self, var1, 1, var3, var2));
        TCBManajer_AddScore(self, var1, var3, ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[150] + (self->pGameData->piGameDataXSize[150] * 0)) + 0) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[150] + (self->pGameData->piGameDataXSize[150] * 0)) + 0)] & 255)))));
        (TCBManajer_ThrowDamage[var2] = false);
        (TCBManajer_DamageType[var2] = 7);
        (TCBManajer_DamageIndex[var2] = 1);
        (TCBManajer_DamageTime[var2] = 0);
        (TCBManajer_DamageOldIndex[var2] = TCBManajer_DamageIndex[var2]);
        (TCBManajer_DamageOldType[var2] = TCBManajer_DamageType[var2]);
        (TCBManajer_tcbPlayer[var2]->md = 876);
        (TCBManajer_bBackVisible = true);
        TCBManajer__TKilx(self, var1, 12624, 12644);
        (TCBManajer_tcbNow->md = 539);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 539:
        TCBManajer__TLoop(self, var1, 10, 540);
        break;
    case 540:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iBackShakeType = 2);
        (TCBManajer_iBackShake = 12);
        TCBManajer_CreatePanelSingle(self, var1, 12627, 2, 100, 205, 0, (TCBManajer_tcbPlayer[var2]->obj->x >> 16), 320);
        (TCBManajer_tcbPlayer[var3]->md = 447);
        (TCBManajer_tcbNow->md = 541);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 541:
        TCBManajer__TLoop(self, var1, 20, 542);
        break;
    case 542:
        (TCBManajer_tcbNow->md = 543);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 543:
        (var2 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iMarkVisible = 0);
        (TCBManajer__cameraPrio = 0);
        (TCBManajer_iEventStatus = 0);
        (TCBManajer_tcbNow->md = 519);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 544:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12627, (var3 + 3), 283, 205, 0, 200, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (var3 + 1));
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 283, 205, 16, 280, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (var3 + 1));
            }
        }
        (TCBManajer_tcbNow->md = 545);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 545:
        (var6 = TCBManajer_tcbNow->_work[13]);
        (var8 = TCBManajer_tcbNow->_work[14]);
        (var5 = (TCBManajer_tcbEffect[1]->obj->x >> 16));
        (var7 = (TCBManajer_tcbEffect[1]->obj->y >> 16));
        if ((TCBManajer_tcbNow->_work[22] > 0)) {
            {
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[22]--));
            }
        } else {
            {
            for ((var2 = 0); (var2 < TCBManajer_tcbEffect[1]->obj->iHitNum); (++var2)) {
                {
                if ((TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] == 2)) {
                    {
                    (var4 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 1)]);
                    (var9 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 2)]);
                    (var3 = var4);
                    if (((TCBManajer_tcbEffect[1]->obj->wObjFlag & 16) != 0)) {
                        {
                        (var3 = (var4 * (-1)));
                        }
                    }
                    if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 50)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 0, 206, (TCBManajer_tcbEffect[1]->obj->wObjFlag & 16), (var5 + var3), (var7 + var9));
                        }
                    } else if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 100)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 1, 206, (TCBManajer_tcbEffect[1]->obj->wObjFlag & 16), (var5 + var3), (var7 + var9));
                        }
                    }
                    (TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] = (-1));
                    (TCBManajer_tcbNow->_work[22] = 6);
                    if ((TCBManajer_tcbNow->_work[10] == var6)) {
                        {
                        (var17 = 12628);
                        }
                    } else {
                        {
                        (var17 = 12627);
                        }
                    }
                    TCBManajer__TKilx(self, var1, var17, var17);
                    if ((TCBManajer_tcbNow->_work[10] == var6)) {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, var17, (var8 + 3), 333, 206, 16, 280, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
                        }
                    } else {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, var17, (var8 + 3), 333, 206, 0, 200, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
                        }
                    }
                    }
                }
                }
            }
            if (((TCBManajer_tcbEffect[1]->obj->wActFlag & 2) != 0)) {
                {
                (TCBManajer_tcbNow->md = 546);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 546:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var4 = TCBManajer_tcbNow->_work[14]);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (var22 = 12628);
            }
        } else {
            {
            (var22 = 12627);
            }
        }
        TCBManajer__TKilx(self, var1, var22, var22);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, var22, (var4 + 3), 307, 205, 16, 280, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, var22, (var4 + 3), 307, 205, 0, 200, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        }
        TCBManajer_LIFE_DEC(self, var1, var4, TCBManajer_EventDamage(self, var1, 1, var3, var4));
        TCBManajer_AddScore(self, var1, var3, ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[150] + (self->pGameData->piGameDataXSize[150] * 0)) + 0) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[150] + (self->pGameData->piGameDataXSize[150] * 0)) + 0)] & 255)))));
        (TCBManajer_tcbNow->md = 547);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 547:
        TCBManajer__TLoop(self, var1, 20, 548);
        break;
    case 548:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iCameraLock = 4);
        (TCBManajer_iEventStatus &= (-513));
        (TCBManajer_iEventStatus |= 1024);
        TCBManajer__TKilx(self, var1, 12624, 12644);
        (var16 = TCBManajer__TaskMake(self, var1, 456, 12624));
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (var16->_work[0] = 1);
            }
        } else {
            {
            (var16->_work[0] = 0);
            }
        }
        (var16->_work[1] = var3);
        (var16->_work[2] = var2);
        (var16->_work[3] = 150);
        (var16->_work[20] = TCBManajer_GetCardAddAtack(self, var1, var3));
        (var16->_work[21] = 0);
        (TCBManajer__cameraPrio = 0);
        (TCBManajer_tcbNow->md = 519);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 549:
        (TCBManajer_tcbNow->_work[10] = (-1));
        (TCBManajer_tcbNow->_work[4] = 0);
        (TCBManajer_tcbNow->md = 550);
        (TCBManajer_tcbNow->lp = 0);
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 550:
        (var2 = (TCBManajer_tcbNow->prio + 1));
        (var3 = TCBManajer_tcbNow->_work[1]);
        if ((TCBManajer_tcbNow->_work[10] != TCBManajer_iPushCounter[var3])) {
            {
            if (((TCBManajer_iPushCounter[var3] - TCBManajer_tcbNow->_work[10]) < 2000)) {
                {
                (var11 = TCBManajer_tcbNow->_work);
                (var11[10] += 141);
                }
            } else {
                {
                (var11 = TCBManajer_tcbNow->_work);
                (var11[10] += 1411);
                }
            }
            if ((TCBManajer_tcbNow->_work[10] > TCBManajer_iPushCounter[var3])) {
                {
                (TCBManajer_tcbNow->_work[10] = TCBManajer_iPushCounter[var3]);
                }
            }
            TCBManajer__TKilx(self, var1, var2, var2);
            TCBManajer_CreateValueObjectB(self, var1, var2, TCBManajer_tcbNow->_work[2], TCBManajer_tcbNow->_work[3], TCBManajer_tcbNow->_work[10], 6, 36, 320, 320, 0, 5, 1);
            }
        }
        if ((TCBManajer_tcbNow->_work[4] != 0)) {
            {
            (TCBManajer_tcbNow->_work[4] = 0);
            (TCBManajer_tcbNow->_work[10] = TCBManajer_iPushCounter[var3]);
            TCBManajer__TKilx(self, var1, var2, var2);
            TCBManajer_CreateValueObjectB(self, var1, var2, TCBManajer_tcbNow->_work[2], TCBManajer_tcbNow->_work[3], TCBManajer_tcbNow->_work[10], 6, 36, 320, 320, 0, 5, 1);
            TCBManajer_CreateValueObjectB(self, var1, var2, TCBManajer_tcbNow->_work[2], TCBManajer_tcbNow->_work[3], TCBManajer_tcbNow->_work[10], 6, 36, 370, (320 + 1), 0, 5, 1);
            }
        }
        break;
    case 551:
        TCBManajer__TLoop(self, var1, 40, 552);
        break;
    case 552:
        (var3 = TCBManajer_iPlayerNo);
        (var2 = (1 - TCBManajer_iPlayerNo));
        (TCBManajer_tcbPlayer[var3]->md = 429);
        (TCBManajer_tcbPlayer[var2]->md = 429);
        if ((TCBManajer_tcbPlayer[var3]->obj->x < TCBManajer_tcbPlayer[var2]->obj->x)) {
            {
            (TCBManajer_tcbNow->_work[10] = 0);
            (TCBManajer_tcbNow->_work[11] = 1);
            }
        } else {
            {
            (TCBManajer_tcbNow->_work[10] = 1);
            (TCBManajer_tcbNow->_work[11] = 0);
            }
        }
        (TCBManajer_tcbNow->md = 553);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 553:
        (var2 = TCBManajer_iPlayerNo);
        (var3 = TCBManajer_iPlayerNo);
        TCBManajer__TKilx(self, var1, 12624, 12655);
        TCBManajer__TKilx(self, var1, 13632, 13689);
        (TCBManajer_bBackVisible = false);
        (TCBManajer_iCameraLock = 6);
        (TCBManajer__cameraPrio = 2);
        TCBManajer_CreatePanelSingle(self, var1, 12624, 5, 144, 200, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 360, 430, 0, 0, 150);
        TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 361, 430, 0, 0, 200);
        (TCBManajer_iPushCounter[0] = TCBManajer_GetAttackSelect(self, var1, 0));
        (var11 = TCBManajer_iPushCounter);
        (var11[0] += TCBManajer_GetDeffenceSelect(self, var1, 0));
        (TCBManajer_iPushCounter[1] = TCBManajer_GetAttackSelect(self, var1, 1));
        (var11 = TCBManajer_iPushCounter);
        (var11[1] += TCBManajer_GetDeffenceSelect(self, var1, 1));
        (TCBManajer_tcbEffect[3] = TCBManajer__TaskMake(self, var1, 549, 12639));
        (TCBManajer_tcbEffect[3]->_work[1] = var2);
        (TCBManajer_tcbEffect[4] = TCBManajer__TaskMake(self, var1, 549, 12641));
        (TCBManajer_tcbEffect[4]->_work[1] = (1 - var3));
        (TCBManajer_iReqSENo = 18);
        TCBManajer_PushSE(self, var1, 18);
        (TCBManajer_tcbNow->_work[18] = 6);
        (TCBManajer_tcbNow->_work[19] = 14);
        if ((TCBManajer_tcbNow->_work[10] == 0)) {
            {
            (TCBManajer_tcbEffect[3]->_work[2] = 4);
            (TCBManajer_tcbEffect[3]->_work[3] = 216);
            (TCBManajer_tcbEffect[4]->_work[2] = 256);
            (TCBManajer_tcbEffect[4]->_work[3] = 216);
            if ((var2 == 0)) {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12633, 3, 78, 428, 0, (-120), 40);
                TCBManajer_CreatePanelSingle(self, var1, 12633, 4, 79, 428, 16, 360, 40);
                }
            } else {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12633, 3, 79, 428, 16, 360, 40);
                TCBManajer_CreatePanelSingle(self, var1, 12633, 4, 78, 428, 0, (-120), 40);
                }
            }
            }
        } else {
            {
            (TCBManajer_tcbEffect[3]->_work[2] = 256);
            (TCBManajer_tcbEffect[3]->_work[3] = 216);
            (TCBManajer_tcbEffect[4]->_work[2] = 4);
            (TCBManajer_tcbEffect[4]->_work[3] = 216);
            if ((var2 == 0)) {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12633, 3, 79, 428, 16, 360, 40);
                TCBManajer_CreatePanelSingle(self, var1, 12633, 4, 78, 428, 0, (-120), 40);
                }
            } else {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12633, 3, 78, 428, 0, (-120), 40);
                TCBManajer_CreatePanelSingle(self, var1, 12633, 4, 79, 428, 16, 360, 40);
                }
            }
            }
        }
        TCBManajer_Voice(self, var1, 0, 0, 9);
        TCBManajer_CreatePanelSingle(self, var1, 12644, 5, 364, 310, 0, 0, 0);
        (TCBManajer_tcbNow->_work[0] = 0);
        (TCBManajer_tcbNow->md = 554);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 554:
        TCBManajer__TLoop(self, var1, 40, 555);
        break;
    case 555:
        TCBManajer_Voice(self, var1, 0, 1, 9);
        (TCBManajer_tcbNow->md = 556);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 556:
        if ((TCBManajer_tcbNow->_work[0] >= 100)) {
            {
            (TCBManajer_tcbNow->_work[22] = 0);
            TCBManajer__TKilx(self, var1, 12626, 12626);
            if ((TCBManajer_iPlayMode == 8)) {
                {
                (TCBManajer_tcbNow->md = 557);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                (TCBManajer_tcbNow->md = 558);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        } else {
            {
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[0]++));
            }
        }
        break;
    case 557:
        (TCBManajer_bEventValueBuf[0] = 2);
        if (((TCBManajer_bEventValue[0][0] == 2) && (TCBManajer_bEventValue[1][0] == 2))) {
            {
            (TCBManajer_tcbNow->md = 558);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 558:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        if ((TCBManajer_iPushCounter[0] >= TCBManajer_iPushCounter[1])) {
            {
            (TCBManajer_tcbEffect[3]->_work[4] = 1);
            }
        }
        if ((TCBManajer_iPushCounter[0] <= TCBManajer_iPushCounter[1])) {
            {
            (TCBManajer_tcbEffect[4]->_work[4] = 1);
            }
        }
        (TCBManajer_tcbNow->md = 559);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 559:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        (TCBManajer_tcbNow->_work[22] = 0);
        (TCBManajer_tcbNow->_work[21] = 220);
        (TCBManajer_tcbNow->md = 560);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 560:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        (var11 = TCBManajer_tcbNow->_work);
        (var11[21] -= 20);
        if ((TCBManajer_tcbNow->_work[21] <= 0)) {
            {
            (TCBManajer_tcbNow->_work[21] = 0);
            for ((var2 = 0); (var2 < TCBManajer_PlayerCardCount[0]); (++var2)) {
                {
                (var11 = TCBManajer_iPushCounter);
                (var11[0] += TCBManajer_GetCardBattlePoint(self, var1, 0, var2));
                }
            }
            for ((var2 = 0); (var2 < TCBManajer_PlayerCardCount[1]); (++var2)) {
                {
                (var11 = TCBManajer_iPushCounter);
                (var11[1] += TCBManajer_GetCardBattlePoint(self, var1, 1, var2));
                }
            }
            (TCBManajer_iReqSENo = 18);
            TCBManajer_PushSE(self, var1, 18);
            (TCBManajer_tcbNow->md = 562);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        TCBManajer__TKilx(self, var1, 12633, 12633);
        for ((var2 = 0); (var2 <= 1); (++var2)) {
            {
            for ((var3 = 0); (var3 < TCBManajer_PlayerCardCount[var2]); (++var3)) {
                {
                (var4 = TCBManajer_PlayerCard[var2][var3]);
                (var4 = TCBManajer_PlayerCardLevel[var2][var3]);
                if ((TCBManajer_tcbPlayer[var2]->obj->x < TCBManajer_tcbPlayer[(1 - var2)]->obj->x)) {
                    {
                    (var5 = self->CardBattleCardPos[(var3 >> 1)]);
                    TCBManajer_CreatePanelSingle(self, var1, 12633, (TCBManajer_tcbNow->_work[(var2 + 18)] + var3), (11 + var4), 301, 0, (var5 - TCBManajer_tcbNow->_work[21]), (((var3 & 1) * 80) + 116));
                    }
                } else {
                    {
                    (var5 = self->CardBattleCardPos[((var3 >> 1) + 4)]);
                    TCBManajer_CreatePanelSingle(self, var1, 12633, (TCBManajer_tcbNow->_work[(var2 + 18)] + var3), (11 + var4), 301, 0, (var5 + TCBManajer_tcbNow->_work[21]), (((var3 & 1) * 80) + 116));
                    }
                }
                }
            }
            }
        }
        return;
    case 562:
        TCBManajer__TLoop(self, var1, 60, 563);
        break;
    case 563:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        if ((TCBManajer_iPushCounter[0] >= TCBManajer_iPushCounter[1])) {
            {
            (TCBManajer_tcbEffect[3]->_work[4] = 1);
            }
        }
        if ((TCBManajer_iPushCounter[0] <= TCBManajer_iPushCounter[1])) {
            {
            (TCBManajer_tcbEffect[4]->_work[4] = 1);
            }
        }
        (TCBManajer_tcbNow->md = 564);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 564:
        if (((TCBManajer_PlayerCardFormationCount[0] <= 0) && (TCBManajer_PlayerCardFormationCount[1] <= 0))) {
            {
            (TCBManajer_tcbNow->md = 569);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 565);
            (TCBManajer_tcbNow->lp = 0);
            (TCBManajer_iReqSENo = 14);
            TCBManajer_PushSE(self, var1, 14);
            }
        }
        break;
    case 565:
        (var2 = TCBManajer_iPlayerNo);
        (var3 = TCBManajer_iPlayerNo);
        (TCBManajer_tcbNow->_work[22] = 0);
        if ((TCBManajer_PlayerCardFormationCount[var2] > 0)) {
            {
            if ((TCBManajer_tcbNow->_work[10] == 0)) {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12638, 5, 365, 310, 0, 120, 150);
                }
            } else {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12638, 5, 365, 310, 0, 360, 150);
                }
            }
            }
        }
        if ((TCBManajer_PlayerCardFormationCount[(1 - var3)] > 0)) {
            {
            if ((TCBManajer_tcbNow->_work[11] == 0)) {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12638, 5, 365, 310, 0, 120, 150);
                }
            } else {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12638, 5, 365, 310, 0, 360, 150);
                }
            }
            }
        }
        (TCBManajer_tcbNow->md = 566);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 566:
        TCBManajer__TLoop(self, var1, 90, 567);
        break;
    case 567:
        ;
        int32_t * * var20 = J2C_NEWARR2(int32_t *, 2, 8);
        if (((TCBManajer_tcbNow->_work[22] >= TCBManajer_PlayerCardFormationCount[0]) && (TCBManajer_tcbNow->_work[22] >= TCBManajer_PlayerCardFormationCount[1]))) {
            {
            TCBManajer__TKilx(self, var1, 12634, 12634);
            TCBManajer__TKilx(self, var1, 12638, 12638);
            (TCBManajer_tcbNow->md = 569);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            for ((var2 = 0); (var2 < 8); (++var2)) {
                {
                (var20[0][var2] = 0);
                (var20[1][var2] = 0);
                }
            }
            TCBManajer__TKilx(self, var1, 12633, 12634);
            TCBManajer_DrawTextClear(self, var1, 0);
            for ((var2 = 0); (var2 <= 1); (++var2)) {
                {
                (var3 = TCBManajer_tcbNow->_work[22]);
                if ((var3 < TCBManajer_PlayerCardFormationCount[var2])) {
                    {
                    (var5 = TCBManajer_PlayerCardFormation[var2][var3]);
                    if ((self->pGameData->piGameData[((self->pGameData->piGameDataPos[50] + (self->pGameData->piGameDataXSize[50] * var5)) + 1)] == 0)) {
                        {
                        for ((var3 = 0); (var3 < TCBManajer_PlayerCardCount[var2]); (++var3)) {
                            {
                            (var6 = TCBManajer_PlayerCard[var2][var3]);
                            (var4 = TCBManajer_PlayerCardLevel[var2][var3]);
                            if (((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var6 + 170)] + (self->pGameData->piGameDataXSize[(var6 + 170)] * 44)) + (var4 * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var6 + 170)] + (self->pGameData->piGameDataXSize[(var6 + 170)] * 44)) + (var4 * 2))] & 255)))) == 0) && (self->pGameData->piGameData[((self->pGameData->piGameDataPos[50] + (self->pGameData->piGameDataXSize[50] * var5)) + 2)] > 0))) {
                                {
                                (var20[var2][var3] = 1);
                                }
                            } else if (((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var6 + 170)] + (self->pGameData->piGameDataXSize[(var6 + 170)] * 44)) + (var4 * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var6 + 170)] + (self->pGameData->piGameDataXSize[(var6 + 170)] * 44)) + (var4 * 2))] & 255)))) == 1) && (self->pGameData->piGameData[((self->pGameData->piGameDataPos[50] + (self->pGameData->piGameDataXSize[50] * var5)) + 3)] > 0))) {
                                {
                                (var20[var2][var3] = 1);
                                }
                            } else if (((((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[(var6 + 170)] + (self->pGameData->piGameDataXSize[(var6 + 170)] * 44)) + (var4 * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[(var6 + 170)] + (self->pGameData->piGameDataXSize[(var6 + 170)] * 44)) + (var4 * 2))] & 255)))) == 2) && (self->pGameData->piGameData[((self->pGameData->piGameDataPos[50] + (self->pGameData->piGameDataXSize[50] * var5)) + 4)] > 0))) {
                                {
                                (var20[var2][var3] = 1);
                                }
                            }
                            }
                        }
                        }
                    } else {
                        {
                        for ((var3 = 0); (var3 < TCBManajer_PlayerCardCount[var2]); (++var3)) {
                            {
                            for ((var4 = 0); (var4 < 8); (++var4)) {
                                {
                                if ((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[50] + (self->pGameData->piGameDataXSize[50] * var5)) + 5) + var4)] == TCBManajer_PlayerCard[var2][var3])) {
                                    {
                                    (var20[var2][var3] = 1);
                                    break;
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
                for ((var3 = 0); (var3 < TCBManajer_PlayerCardCount[var2]); (++var3)) {
                    {
                    (var4 = TCBManajer_PlayerCard[var2][var3]);
                    (var4 = TCBManajer_PlayerCardLevel[var2][var3]);
                    if ((TCBManajer_tcbPlayer[var2]->obj->x < TCBManajer_tcbPlayer[(1 - var2)]->obj->x)) {
                        {
                        (var5 = self->CardBattleCardPos[(var3 >> 1)]);
                        if ((var20[var2][var3] == 0)) {
                            {
                            TCBManajer_CreatePanelSingle(self, var1, 12633, (TCBManajer_tcbNow->_work[(var2 + 18)] + var3), (var4 + 11), 301, 0, var5, (((var3 & 1) * 80) + 116));
                            }
                        } else {
                            {
                            TCBManajer_CreatePanelSingle(self, var1, 12633, (TCBManajer_tcbNow->_work[(var2 + 18)] + var3), (var4 + 22), 301, 0, var5, (((var3 & 1) * 80) + 116));
                            }
                        }
                        }
                    } else {
                        {
                        (var5 = self->CardBattleCardPos[((var3 >> 1) + 4)]);
                        if ((var20[var2][var3] == 0)) {
                            {
                            TCBManajer_CreatePanelSingle(self, var1, 12633, (TCBManajer_tcbNow->_work[(var2 + 18)] + var3), (var4 + 11), 301, 0, var5, (((var3 & 1) * 80) + 116));
                            }
                        } else {
                            {
                            TCBManajer_CreatePanelSingle(self, var1, 12633, (TCBManajer_tcbNow->_work[(var2 + 18)] + var3), (var4 + 22), 301, 0, var5, (((var3 & 1) * 80) + 116));
                            }
                        }
                        }
                    }
                    }
                }
                if ((TCBManajer_PlayerCardFormationCount[var2] > TCBManajer_tcbNow->_work[22])) {
                    {
                    if ((TCBManajer_tcbNow->_work[(var2 + 10)] == 0)) {
                        {
                        TCBManajer_GDTString(self, var1, 0, self->GameData_TextPage[((TCBManajer_iLanguage * 3) + 0)], TCBManajer_PlayerCardFormation[var2][TCBManajer_tcbNow->_work[22]], 12634, 330, 40, 276, 16);
                        }
                    } else {
                        {
                        TCBManajer_GDTString(self, var1, 0, self->GameData_TextPage[((TCBManajer_iLanguage * 3) + 0)], TCBManajer_PlayerCardFormation[var2][TCBManajer_tcbNow->_work[22]], 12634, 330, 298, 276, 16);
                        }
                    }
                    }
                }
                }
            }
            (var11 = TCBManajer_iPushCounter);
            (var11[0] += TCBManajer_GetCardBattlePointFm(self, var1, 0, TCBManajer_tcbNow->_work[22]));
            (var11 = TCBManajer_iPushCounter);
            (var11[1] += TCBManajer_GetCardBattlePointFm(self, var1, 1, TCBManajer_tcbNow->_work[22]));
            (TCBManajer_iReqSENo = 18);
            TCBManajer_PushSE(self, var1, 18);
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[22]++));
            (TCBManajer_tcbNow->md = 568);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 568:
        TCBManajer__TLoop(self, var1, 60, 567);
        break;
    case 569:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        if ((TCBManajer_iPushCounter[0] >= TCBManajer_iPushCounter[1])) {
            {
            (TCBManajer_tcbEffect[3]->_work[4] = 1);
            }
        }
        if ((TCBManajer_iPushCounter[0] <= TCBManajer_iPushCounter[1])) {
            {
            (TCBManajer_tcbEffect[4]->_work[4] = 1);
            }
        }
        (TCBManajer_tcbNow->md = 570);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 570:
        TCBManajer__TLoop(self, var1, 40, 571);
        break;
    case 571:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        TCBManajer__TKilx(self, var1, 12633, 12633);
        for ((var2 = 0); (var2 <= 1); (++var2)) {
            {
            (var15 = 0);
            if ((TCBManajer_tcbPlayer[var2]->obj->x < TCBManajer_tcbPlayer[(1 - var2)]->obj->x)) {
                {
                (var17 = 162);
                }
            } else {
                {
                (var15 = 1);
                (var17 = 173);
                }
            }
            for ((var5 = 0); (var5 < TCBManajer_PlayerCardCount[var2]); (++var5)) {
                {
                (var6 = TCBManajer_PlayerCard[var2][var5]);
                (var7 = TCBManajer_PlayerCardLevel[var2][var5]);
                (var6 = self->CardBattleCardPos[((var15 << 2) + (var5 >> 1))]);
                TCBManajer_CreatePanelSingle(self, var1, 12633, (TCBManajer_tcbNow->_work[(var2 + 18)] + var5), (var17 + var7), 301, 0, var6, (((var5 & 1) * 80) + 116));
                }
            }
            }
        }
        (TCBManajer_tcbNow->md = 572);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 572:
        TCBManajer__TLoop(self, var1, 3, 573);
        break;
    case 573:
        TCBManajer__TKilx(self, var1, 12634, 12634);
        TCBManajer_CreatePanelSingle(self, var1, 12634, 5, 392, 304, 0, 240, 140);
        (TCBManajer_iReqSENo = 3);
        TCBManajer_PushSE(self, var1, 3);
        (TCBManajer_tcbNow->md = 574);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 574:
        TCBManajer__TLoop(self, var1, 15, 575);
        break;
    case 575:
        if ((TCBManajer_iPushCounter[0] == TCBManajer_iPushCounter[1])) {
            {
            (TCBManajer_tcbNow->md = 578);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 576);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 576:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        TCBManajer__TKilx(self, var1, 12633, 12633);
        if ((TCBManajer_iPushCounter[0] > TCBManajer_iPushCounter[1])) {
            {
            if ((TCBManajer_iPlayerNo == 0)) {
                {
                TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 272, 12338, 0, 220, 100);
                }
            }
            }
        } else if ((1 == TCBManajer_iPlayerNo)) {
            {
            TCBManajer_CreatePanelSingle(self, var1, 12626, 5, 272, 12338, 0, 220, 100);
            }
        }
        for ((var3 = 0); (var3 <= 1); (++var3)) {
            {
            (var18 = 11);
            (var14 = 0);
            if ((TCBManajer_tcbPlayer[var3]->obj->x < TCBManajer_tcbPlayer[(1 - var3)]->obj->x)) {
                {
                (var15 = var14);
                if ((TCBManajer_iPushCounter[var3] < TCBManajer_iPushCounter[(1 - var3)])) {
                    {
                    (var18 = 77);
                    (var15 = var14);
                    }
                }
                }
            } else {
                {
                (var14 = 1);
                (var15 = var14);
                if ((TCBManajer_iPushCounter[var3] < TCBManajer_iPushCounter[(1 - var3)])) {
                    {
                    (var18 = 121);
                    (var15 = var14);
                    }
                }
                }
            }
            for ((var5 = 0); (var5 < TCBManajer_PlayerCardCount[var3]); (++var5)) {
                {
                (var6 = TCBManajer_PlayerCard[var3][var5]);
                (var6 = TCBManajer_PlayerCardLevel[var3][var5]);
                (var7 = self->CardBattleCardPos[((var15 << 2) + (var5 >> 1))]);
                TCBManajer_CreatePanelSingle(self, var1, 12633, (TCBManajer_tcbNow->_work[(var3 + 18)] + var5), (var18 + var6), 301, 0, var7, (((var5 & 1) * 80) + 116));
                }
            }
            }
        }
        (TCBManajer_tcbNow->md = 577);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 577:
        TCBManajer__TLoop(self, var1, 80, 578);
        break;
    case 578:
        TCBManajer__TKilx(self, var1, 12633, 12633);
        for ((var3 = 0); (var3 <= 1); (++var3)) {
            {
            (var18 = 66);
            (var14 = 0);
            if ((TCBManajer_tcbPlayer[var3]->obj->x < TCBManajer_tcbPlayer[(1 - var3)]->obj->x)) {
                {
                (var15 = var14);
                if ((TCBManajer_iPushCounter[var3] < TCBManajer_iPushCounter[(1 - var3)])) {
                    {
                    (var18 = 0);
                    (var15 = var14);
                    }
                }
                }
            } else {
                {
                (var14 = 1);
                (var15 = var14);
                if ((TCBManajer_iPushCounter[var3] < TCBManajer_iPushCounter[(1 - var3)])) {
                    {
                    (var18 = 0);
                    (var15 = var14);
                    }
                }
                }
            }
            for ((var5 = 0); (var5 < TCBManajer_PlayerCardCount[var3]); (++var5)) {
                {
                if ((var18 > 0)) {
                    {
                    (var6 = TCBManajer_PlayerCard[var3][var5]);
                    (var6 = TCBManajer_PlayerCardLevel[var3][var5]);
                    (var7 = self->CardBattleCardPos[((var15 << 2) + (var5 >> 1))]);
                    TCBManajer_CreatePanelSingle(self, var1, 12632, (TCBManajer_tcbNow->_work[(var3 + 18)] + var5), (var18 + var6), 301, 0, var7, (((var5 & 1) * 80) + 116));
                    }
                }
                }
            }
            }
        }
        (TCBManajer_tcbNow->md = 579);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 579:
        TCBManajer__TLoop(self, var1, 10, 580);
        break;
    case 580:
        (TCBManajer_tcbNow->md = 581);
        (TCBManajer_tcbNow->lp = 0);
        (TCBManajer_iCameraLock = 3);
        break;
    case 581:
        (var2 = TCBManajer_iPlayerNo);
        (var2 = TCBManajer_iPlayerNo);
        (TCBManajer_tcbNow->_work[22] = (-200));
        TCBManajer__TKilx(self, var1, 12633, 12634);
        if ((TCBManajer_iPushCounter[0] >= TCBManajer_iPushCounter[1])) {
            {
            if ((TCBManajer_tcbPlayer[0]->obj->x < TCBManajer_tcbPlayer[1]->obj->x)) {
                {
                (TCBManajer_tcbNow->_work[22] = (-200));
                TCBManajer_CreatePanelSingle(self, var1, 12634, 3, 78, 430, 0, (-120), 40);
                }
            } else {
                {
                (TCBManajer_tcbNow->_work[22] = 200);
                TCBManajer_CreatePanelSingle(self, var1, 12634, 3, 79, 430, 16, 360, 40);
                }
            }
            (TCBManajer_tcbNow->md = 582);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 584);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        }
        break;
    case 582:
        TCBManajer__TKilx(self, var1, 12633, 12633);
        if ((TCBManajer_tcbPlayer[0]->obj->x < TCBManajer_tcbPlayer[1]->obj->x)) {
            {
            (var11 = TCBManajer_tcbNow->_work);
            (var11[22] += 20);
            if ((TCBManajer_tcbNow->_work[22] > 0)) {
                {
                (TCBManajer_tcbNow->_work[22] = 0);
                (TCBManajer_tcbNow->md = 583);
                (TCBManajer_tcbNow->lp = 0);
                TCBManajer_Voice(self, var1, 0, 0, 10);
                }
            }
            (TCBManajer_tcbEffect[20] = TCBManajer_CreatePanelSingle(self, var1, 12633, 3, 320, 201, 0, (TCBManajer_tcbNow->_work[22] + 280), 220));
            (TCBManajer_tcbEffect[20]->_work[20] = 1);
            TCBManajer_CreatePanelSingle(self, var1, 12633, 3, 321, 201, 0, (TCBManajer_tcbNow->_work[22] + 280), 220);
            }
        } else {
            {
            (var11 = TCBManajer_tcbNow->_work);
            (var11[22] -= 20);
            if ((TCBManajer_tcbNow->_work[22] < 0)) {
                {
                (TCBManajer_tcbNow->_work[22] = 0);
                (TCBManajer_tcbNow->md = 583);
                (TCBManajer_tcbNow->lp = 0);
                TCBManajer_Voice(self, var1, 0, 0, 10);
                }
            }
            (TCBManajer_tcbEffect[20] = TCBManajer_CreatePanelSingle(self, var1, 12633, 3, 320, 201, 16, (TCBManajer_tcbNow->_work[22] + 200), 220));
            (TCBManajer_tcbEffect[20]->_work[20] = 1);
            TCBManajer_CreatePanelSingle(self, var1, 12633, 3, 321, 201, 16, (TCBManajer_tcbNow->_work[22] + 200), 220);
            }
        }
        break;
    case 583:
        if (((TCBManajer_tcbEffect[20]->obj->wActFlag & 2) != 0)) {
            {
            (TCBManajer_tcbNow->md = 584);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 584:
        TCBManajer__TKilx(self, var1, 12633, 12634);
        if ((TCBManajer_iPushCounter[0] <= TCBManajer_iPushCounter[1])) {
            {
            if ((TCBManajer_tcbPlayer[1]->obj->x < TCBManajer_tcbPlayer[0]->obj->x)) {
                {
                (TCBManajer_tcbNow->_work[22] = (-200));
                TCBManajer_CreatePanelSingle(self, var1, 12634, 4, 78, 430, 0, (-120), 40);
                }
            } else {
                {
                (TCBManajer_tcbNow->_work[22] = 200);
                TCBManajer_CreatePanelSingle(self, var1, 12634, 4, 79, 430, 16, 360, 40);
                }
            }
            (TCBManajer_tcbNow->md = 585);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 587);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        }
        break;
    case 585:
        TCBManajer__TKilx(self, var1, 12633, 12633);
        if ((TCBManajer_tcbPlayer[1]->obj->x < TCBManajer_tcbPlayer[0]->obj->x)) {
            {
            (var11 = TCBManajer_tcbNow->_work);
            (var11[22] += 20);
            if ((TCBManajer_tcbNow->_work[22] > 0)) {
                {
                (TCBManajer_tcbNow->_work[22] = 0);
                (TCBManajer_tcbNow->md = 586);
                (TCBManajer_tcbNow->lp = 0);
                TCBManajer_Voice(self, var1, 0, 1, 10);
                }
            }
            (TCBManajer_tcbEffect[20] = TCBManajer_CreatePanelSingle(self, var1, 12633, 4, 320, 201, 0, (TCBManajer_tcbNow->_work[22] + 280), 220));
            (TCBManajer_tcbEffect[20]->_work[20] = 2);
            TCBManajer_CreatePanelSingle(self, var1, 12633, 4, 321, 201, 0, (TCBManajer_tcbNow->_work[22] + 280), 220);
            }
        } else {
            {
            (var11 = TCBManajer_tcbNow->_work);
            (var11[22] -= 20);
            if ((TCBManajer_tcbNow->_work[22] < 0)) {
                {
                (TCBManajer_tcbNow->_work[22] = 0);
                (TCBManajer_tcbNow->md = 586);
                (TCBManajer_tcbNow->lp = 0);
                TCBManajer_Voice(self, var1, 0, 1, 10);
                }
            }
            (TCBManajer_tcbEffect[20] = TCBManajer_CreatePanelSingle(self, var1, 12633, 4, 320, 201, 16, (TCBManajer_tcbNow->_work[22] + 200), 220));
            (TCBManajer_tcbEffect[20]->_work[20] = 2);
            TCBManajer_CreatePanelSingle(self, var1, 12633, 4, 321, 201, 16, (TCBManajer_tcbNow->_work[22] + 200), 220);
            }
        }
        break;
    case 586:
        if (((TCBManajer_tcbEffect[20]->obj->wActFlag & 2) != 0)) {
            {
            (TCBManajer_tcbNow->md = 587);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 587:
        TCBManajer__TKilx(self, var1, 12632, 12632);
        (TCBManajer_iEventStatus = 769);
        if ((TCBManajer_iPushCounter[0] == TCBManajer_iPushCounter[1])) {
            {
            (TCBManajer_iCameraLock = 4);
            TCBManajer__TKilx(self, var1, 12625, 12644);
            TCBManajer__TKilx(self, var1, 13632, 13689);
            (TCBManajer_tcbNow->md = 648);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        } else {
            {
            (TCBManajer_iCameraLock = 4);
            (TCBManajer_tcbNow->md = 588);
            (TCBManajer_tcbNow->lp = 0);
            TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
            }
        }
        break;
    case 588:
        (TCBManajer_iCameraLock = 4);
        TCBManajer__TKilx(self, var1, 12625, 12644);
        TCBManajer__TKilx(self, var1, 13632, 13689);
        (TCBManajer_tcbNow->md = 652);
        (TCBManajer_tcbNow->lp = 0);
        if ((TCBManajer_iPushCounter[0] >= TCBManajer_iPushCounter[1])) {
            {
            (var11 = TCBManajer_PlayerEventFlag);
            (var11[0] |= 1024);
            (var11 = TCBManajer_PlayerEventFlag);
            (var11[1] |= 4);
            (TCBManajer_pushCounter[0] = 51);
            (TCBManajer_pushCounter[1] = 49);
            }
        } else {
            {
            (var11 = TCBManajer_PlayerEventFlag);
            (var11[0] |= 4);
            (var11 = TCBManajer_PlayerEventFlag);
            (var11[1] |= 1024);
            (TCBManajer_pushCounter[0] = 49);
            (TCBManajer_pushCounter[1] = 51);
            }
        }
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 589:
        (var3 = TCBManajer_iPlayerNo);
        (var4 = (1 - TCBManajer_iPlayerNo));
        (var2 = TCBManajer_GetCardAddAtack(self, var1, var3));
        if ((TCBManajer_iPushCounter[var3] == TCBManajer_iPushCounter[var4])) {
            {
            (TCBManajer_tcbNow->md = 590);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            if ((TCBManajer_iPushCounter[var3] > TCBManajer_iPushCounter[var4])) {
                {
                (TCBManajer_tcbNow->_work[13] = var3);
                (TCBManajer_tcbNow->_work[14] = var4);
                (var11 = TCBManajer_PlayerEventFlag);
                (var11[var3] |= 1024);
                (var11 = TCBManajer_PlayerEventFlag);
                (var11[var4] |= 4);
                }
            } else {
                {
                (TCBManajer_tcbNow->_work[13] = var4);
                (TCBManajer_tcbNow->_work[14] = var3);
                (var11 = TCBManajer_PlayerEventFlag);
                (var11[var4] |= 1024);
                (var11 = TCBManajer_PlayerEventFlag);
                (var11[var3] |= 4);
                }
            }
            TCBManajer__TKilx(self, var1, 12625, 12625);
            TCBManajer__TKilx(self, var1, 12627, 12627);
            if ((var2 > 0)) {
                {
                (TCBManajer_tcbNow->md = 611);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                (TCBManajer_tcbNow->md = 601);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 590:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        TCBManajer__TKilx(self, var1, 12625, 12625);
        TCBManajer__TKilx(self, var1, 12627, 12627);
        TCBManajer__TKilx(self, var1, 12628, 12628);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (TCBManajer_tcbEffect[0] = TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 283, 205, 0, 200, 220));
            (TCBManajer_tcbEffect[0]->_work[20] = (var3 + 1));
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (var2 + 3), 283, 205, 16, 280, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (var3 + 1));
            }
        } else {
            {
            (TCBManajer_tcbEffect[0] = TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 283, 205, 16, 280, 220));
            (TCBManajer_tcbEffect[0]->_work[20] = (var3 + 1));
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (var2 + 3), 283, 205, 0, 200, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (var3 + 1));
            }
        }
        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 381, 207, 0, 220, 140);
        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 387, 257, 0, 0, 0);
        (TCBManajer_tcbNow->md = 591);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 591:
        (TCBManajer_tcbNow->md = 592);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 592:
        TCBManajer__TLoop(self, var1, 60, 593);
        break;
    case 593:
        (var2 = TCBManajer_tcbNow->_work[13]);
        (var3 = TCBManajer_tcbNow->_work[14]);
        TCBManajer__TKilx(self, var1, 12628, 12628);
        if ((TCBManajer_tcbNow->_work[10] == var2)) {
            {
            (TCBManajer_CreatePanelSingle(self, var1, 12628, (var2 + 3), 307, 205, 0, 200, 220)->_work[20] = (TCBManajer_tcbNow->_work[13] + 1));
            (TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 307, 205, 16, 280, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        } else {
            {
            (TCBManajer_CreatePanelSingle(self, var1, 12628, (var2 + 3), 307, 205, 16, 280, 220)->_work[20] = (TCBManajer_tcbNow->_work[13] + 1));
            (TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 307, 205, 0, 200, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        }
        TCBManajer_LIFE_DEC(self, var1, var2, TCBManajer_EventDamage(self, var1, 1, var3, var2));
        TCBManajer_LIFE_DEC(self, var1, var3, TCBManajer_EventDamage(self, var1, 1, var2, var3));
        (TCBManajer_tcbNow->md = 594);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 594:
        TCBManajer__TLoop(self, var1, 50, 595);
        break;
    case 595:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iCameraLock = 4);
        (TCBManajer_PlayerAir[var2] = true);
        (TCBManajer_PlayerYPos[var2] = 0);
        (TCBManajer_ThrowDamage[var2] = false);
        (TCBManajer_DamageType[var2] = 7);
        (TCBManajer_DamageIndex[var2] = 1);
        (TCBManajer_DamageTime[var2] = 0);
        (TCBManajer_DamageOldIndex[var2] = TCBManajer_DamageIndex[var2]);
        (TCBManajer_DamageOldType[var2] = TCBManajer_DamageType[var2]);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (TCBManajer_PlayerXPos[var3] = (TCBManajer_iBackXPos + 7864320));
            (TCBManajer_PlayerOldXPos[var3] = TCBManajer_PlayerXPos[var3]);
            (TCBManajer_PlayerXPos[var2] = (TCBManajer_iBackXPos + 19660800));
            (TCBManajer_PlayerOldXPos[var2] = TCBManajer_PlayerXPos[var2]);
            }
        } else {
            {
            (TCBManajer_PlayerXPos[var3] = (TCBManajer_iBackXPos + 19660800));
            (TCBManajer_PlayerOldXPos[var3] = TCBManajer_PlayerXPos[var3]);
            (TCBManajer_PlayerXPos[var2] = (TCBManajer_iBackXPos + 7864320));
            (TCBManajer_PlayerOldXPos[var2] = TCBManajer_PlayerXPos[var2]);
            }
        }
        (TCBManajer_tcbPlayer[var2]->md = 876);
        (TCBManajer_PlayerAir[var3] = true);
        (TCBManajer_PlayerYPos[var3] = 0);
        (TCBManajer_ThrowDamage[var3] = false);
        (TCBManajer_DamageType[var3] = 7);
        (TCBManajer_DamageIndex[var3] = 1);
        (TCBManajer_DamageTime[var3] = 0);
        (TCBManajer_DamageOldIndex[var3] = TCBManajer_DamageIndex[var3]);
        (TCBManajer_DamageOldType[var3] = TCBManajer_DamageType[var3]);
        (TCBManajer_tcbPlayer[var3]->md = 876);
        (TCBManajer_bBackVisible = true);
        TCBManajer__TKilx(self, var1, 12624, 12644);
        (TCBManajer_tcbNow->md = 596);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 596:
        TCBManajer__TLoop(self, var1, 10, 597);
        break;
    case 597:
        (var2 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iBackShakeType = 2);
        (TCBManajer_iBackShake = 12);
        (TCBManajer_tcbNow->md = 598);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 598:
        TCBManajer__TLoop(self, var1, 20, 599);
        break;
    case 599:
        (TCBManajer_tcbNow->md = 600);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 600:
        (var2 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iMarkVisible = 0);
        (TCBManajer__cameraPrio = 0);
        (TCBManajer_iEventStatus = 0);
        (TCBManajer_tcbNow->md = 519);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 601:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12627, (var3 + 3), 282, 205, 0, 200, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[13] + 1));
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12627, (var3 + 3), 282, 205, 16, 280, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[13] + 1));
            }
        }
        (TCBManajer_tcbNow->_work[22] = 0);
        (TCBManajer_tcbNow->md = 602);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 602:
        (var2 = TCBManajer_tcbNow->_work[13]);
        (var5 = TCBManajer_tcbNow->_work[14]);
        (var6 = (TCBManajer_tcbEffect[1]->obj->x >> 16));
        (var7 = (TCBManajer_tcbEffect[1]->obj->y >> 16));
        if ((TCBManajer_tcbNow->_work[22] > 0)) {
            {
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[22]--));
            }
        } else {
            {
            (TCBManajer_EventHitStop = 0);
            for ((var2 = 0); (var2 < TCBManajer_tcbEffect[1]->obj->iHitNum); (++var2)) {
                {
                if ((TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] == 2)) {
                    {
                    (var4 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 1)]);
                    (var8 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 2)]);
                    (var3 = var4);
                    if (((TCBManajer_tcbEffect[1]->obj->wObjFlag & 16) != 0)) {
                        {
                        (var3 = (var4 * (-1)));
                        }
                    }
                    if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 50)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 0, 205, 0, (var6 + var3), (var7 + var8));
                        }
                    } else if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 100)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 1, 205, 0, (var6 + var3), (var7 + var8));
                        }
                    }
                    (TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] = (-1));
                    (TCBManajer_EventHitStop = 1);
                    (TCBManajer_tcbNow->_work[22] = 6);
                    (TCBManajer_iEventBackScroll = false);
                    TCBManajer__TKilx(self, var1, 12634, 12634);
                    (TCBManajer_iCameraLock = 5);
                    TCBManajer__TKilx(self, var1, 12628, 12628);
                    if ((TCBManajer_tcbNow->_work[0] == 0)) {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, 12628, (var5 + 3), 333, 206, 16, 240, 220)->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                        }
                    } else {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, 12628, (var5 + 3), 333, 206, 0, 240, 220)->_work[20] = (TCBManajer_tcbNow->_work[2] + 1));
                        }
                    }
                    }
                }
                }
            }
            if (((TCBManajer_tcbEffect[1]->obj->wActFlag & 2) != 0)) {
                {
                (TCBManajer_tcbNow->md = 603);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 603:
        (var2 = TCBManajer_tcbNow->_work[13]);
        (var3 = TCBManajer_tcbNow->_work[14]);
        TCBManajer__TKilx(self, var1, 12628, 12629);
        if ((TCBManajer_tcbNow->_work[10] == var2)) {
            {
            (TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 286, 205, 16, 280, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        } else {
            {
            (TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 286, 205, 0, 200, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        }
        (TCBManajer_tcbNow->md = 604);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 604:
        TCBManajer__TLoop(self, var1, 50, 605);
        break;
    case 605:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iCameraLock = 4);
        (TCBManajer_PlayerAir[var2] = true);
        (TCBManajer_PlayerYPos[var2] = 0);
        TCBManajer_LIFE_DEC(self, var1, var2, TCBManajer_EventDamage(self, var1, 1, var3, var2));
        (TCBManajer_ThrowDamage[var2] = false);
        (TCBManajer_DamageType[var2] = 7);
        (TCBManajer_DamageIndex[var2] = 1);
        (TCBManajer_DamageTime[var2] = 0);
        (TCBManajer_DamageOldIndex[var2] = TCBManajer_DamageIndex[var2]);
        (TCBManajer_DamageOldType[var2] = TCBManajer_DamageType[var2]);
        (TCBManajer_tcbPlayer[var2]->md = 876);
        (TCBManajer_bBackVisible = true);
        TCBManajer__TKilx(self, var1, 12624, 12644);
        (TCBManajer_tcbNow->md = 606);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 606:
        TCBManajer__TLoop(self, var1, 10, 607);
        break;
    case 607:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iBackShakeType = 2);
        (TCBManajer_iBackShake = 12);
        TCBManajer_CreatePanelSingle(self, var1, 12627, 2, 100, 205, 0, (TCBManajer_tcbPlayer[var2]->obj->x >> 16), 320);
        (TCBManajer_tcbPlayer[var3]->md = 447);
        (TCBManajer_tcbNow->md = 608);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 608:
        TCBManajer__TLoop(self, var1, 20, 609);
        break;
    case 609:
        (TCBManajer_tcbNow->md = 610);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 610:
        (var2 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iMarkVisible = 0);
        (TCBManajer__cameraPrio = 0);
        (TCBManajer_iEventStatus = 0);
        (TCBManajer_tcbNow->md = 519);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 611:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12627, (var3 + 3), 283, 205, 0, 200, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (var3 + 1));
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12627, (var3 + 3), 283, 205, 16, 280, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (var3 + 1));
            }
        }
        (TCBManajer_tcbNow->md = 612);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 612:
        (var8 = TCBManajer_tcbNow->_work[13]);
        (var7 = TCBManajer_tcbNow->_work[14]);
        (var5 = (TCBManajer_tcbEffect[1]->obj->x >> 16));
        (var6 = (TCBManajer_tcbEffect[1]->obj->y >> 16));
        if ((TCBManajer_tcbNow->_work[22] > 0)) {
            {
            (var12 = TCBManajer_tcbNow->_work);
            (var10002 = (var12[22]--));
            }
        } else {
            {
            for ((var2 = 0); (var2 < TCBManajer_tcbEffect[1]->obj->iHitNum); (++var2)) {
                {
                if ((TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] == 2)) {
                    {
                    (var4 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 1)]);
                    (var9 = TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 2)]);
                    (var3 = var4);
                    if (((TCBManajer_tcbEffect[1]->obj->wObjFlag & 16) != 0)) {
                        {
                        (var3 = (var4 * (-1)));
                        }
                    }
                    if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 50)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 0, 206, (TCBManajer_tcbEffect[1]->obj->wObjFlag & 16), (var5 + var3), (var6 + var9));
                        }
                    } else if ((TCBManajer_tcbEffect[1]->obj->OptData[1] == 100)) {
                        {
                        TCBManajer_CreatePanelSingle(self, var1, 12629, 5, 1, 206, (TCBManajer_tcbEffect[1]->obj->wObjFlag & 16), (var5 + var3), (var6 + var9));
                        }
                    }
                    (TCBManajer_tcbEffect[1]->obj->hit[((var2 * 5) + 0)] = (-1));
                    (TCBManajer_tcbNow->_work[22] = 6);
                    TCBManajer__TKilx(self, var1, 12628, 12628);
                    if ((TCBManajer_tcbNow->_work[10] == var8)) {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, 12628, (var7 + 3), 333, 206, 16, 280, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
                        }
                    } else {
                        {
                        (TCBManajer_CreatePanelSingle(self, var1, 12628, (var7 + 3), 333, 206, 0, 200, 220)->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
                        }
                    }
                    }
                }
                }
            }
            if (((TCBManajer_tcbEffect[1]->obj->wActFlag & 2) != 0)) {
                {
                (TCBManajer_tcbNow->md = 613);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 613:
        (var2 = TCBManajer_tcbNow->_work[13]);
        (var3 = TCBManajer_tcbNow->_work[14]);
        TCBManajer__TKilx(self, var1, 12628, 12628);
        if ((TCBManajer_tcbNow->_work[10] == var2)) {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 307, 205, 16, 280, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        } else {
            {
            (TCBManajer_tcbEffect[1] = TCBManajer_CreatePanelSingle(self, var1, 12628, (var3 + 3), 307, 205, 0, 200, 220));
            (TCBManajer_tcbEffect[1]->_work[20] = (TCBManajer_tcbNow->_work[14] + 1));
            }
        }
        TCBManajer_LIFE_DEC(self, var1, var3, TCBManajer_EventDamage(self, var1, 1, var2, var3));
        (TCBManajer_tcbNow->md = 614);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 614:
        TCBManajer__TLoop(self, var1, 20, 615);
        break;
    case 615:
        (var3 = TCBManajer_tcbNow->_work[13]);
        (var2 = TCBManajer_tcbNow->_work[14]);
        (TCBManajer_iCameraLock = 4);
        (TCBManajer_iEventStatus &= (-513));
        (TCBManajer_iEventStatus |= 1024);
        TCBManajer__TKilx(self, var1, 12624, 12644);
        (var16 = TCBManajer__TaskMake(self, var1, 456, 12624));
        if ((TCBManajer_tcbNow->_work[10] == var3)) {
            {
            (var16->_work[0] = 1);
            }
        } else {
            {
            (var16->_work[0] = 0);
            }
        }
        (var16->_work[1] = var3);
        (var16->_work[2] = var2);
        (var16->_work[3] = 150);
        (var16->_work[20] = TCBManajer_GetCardAddAtack(self, var1, var3));
        (var16->_work[21] = 0);
        (TCBManajer__cameraPrio = 0);
        (TCBManajer_tcbNow->md = 519);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 616:
        (TCBManajer_iPushCounter[0] = 0);
        (TCBManajer_tcbNow->_work[0] = (-1));
        (TCBManajer_tcbNow->_work[1] = (-1));
        (TCBManajer_tcbNow->md = 617);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 617:
        (var2 = (TCBManajer_tcbNow->prio + 1));
        (var4 = TCBManajer_tcbNow->_work[2]);
        (var3 = TCBManajer_tcbNow->_work[3]);
        if (((TCBManajer_tcbNow->_work[0] != TCBManajer_iPushCounter[0]) || (TCBManajer_tcbNow->_work[1] != TCBManajer_iPushCounter[1]))) {
            {
            (TCBManajer_tcbNow->_work[0] = TCBManajer_iPushCounter[0]);
            (TCBManajer_tcbNow->_work[1] = TCBManajer_iPushCounter[1]);
            if ((TCBManajer_tcbNow->_work[4] == 0)) {
                {
                TCBManajer__TKilx(self, var1, var2, var2);
                TCBManajer_CreateValueObjectB(self, var1, var2, var4, var3, TCBManajer_iPushCounter[0], 3, 28, 280, 12356, 0, 5, 0);
                TCBManajer_CreatePanelSingle(self, var1, var2, 5, 259, 12338, 0, (var4 + 90), var3);
                (var4 += 356);
                TCBManajer_CreateValueObjectB(self, var1, var2, var4, var3, TCBManajer_iPushCounter[1], 3, 28, 280, 12356, 0, 5, 0);
                TCBManajer_CreatePanelSingle(self, var1, var2, 5, 259, 12338, 0, (var4 + 90), var3);
                }
            } else {
                {
                TCBManajer__TKilx(self, var1, var2, var2);
                TCBManajer_CreateValueObjectB(self, var1, var2, var4, var3, TCBManajer_iPushCounter[0], 3, 28, 280, 12356, 0, 5, 0);
                TCBManajer_CreatePanelSingle(self, var1, var2, 5, 259, 12338, 0, (var4 + 90), var3);
                (var4 += 356);
                TCBManajer_CreateValueObjectB(self, var1, var2, var4, var3, TCBManajer_iPushCounter[1], 3, 28, 280, 12356, 0, 5, 0);
                TCBManajer_CreatePanelSingle(self, var1, var2, 5, 259, 12338, 0, (var4 + 90), var3);
                }
            }
            }
        }
        break;
    case 618:
        (TCBManajer_iPushCounter[1] = 0);
        (TCBManajer_tcbNow->_work[0] = 40);
        (TCBManajer_tcbNow->md = 619);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 619:
        (var12 = TCBManajer_tcbNow->_work);
        (var10002 = (var12[0]--));
        if ((TCBManajer_tcbNow->_work[0] <= 0)) {
            {
            (TCBManajer_tcbNow->_work[0] = (self->pGameData->piGameData[((self->pGameData->piGameDataPos[147] + (self->pGameData->piGameDataXSize[147] * 0)) + TCBManajer_CPULevel[1])] + (TCBManajer_CPURand[0] % 6)));
            (var12 = TCBManajer_iPushCounter);
            (var10002 = (var12[1]++));
            }
        }
        break;
    case 620:
        (TCBManajer_tcbNow->_work[10] = 0);
        (TCBManajer_tcbNow->_work[11] = 0);
        (TCBManajer_tcbNow->_work[12] = (TCBManajer_CPURand[0] % self->pGameData->piGameDataYSize[148]));
        (TCBManajer_tcbNow->md = 621);
        (TCBManajer_tcbNow->lp = 0);
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 621:
        if ((TCBManajer_iPlayMode == 8)) {
            {
            (var2 = 6);
            }
        } else {
            {
            (var2 = TCBManajer_CPULevel[1]);
            }
        }
        (var4 = ((TCBManajer_CPURand[0] % 6) + (var2 << 3)));
        (TCBManajer_pushButtonCounter = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + 0) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + 0)] & 255)))));
        TCBManajer__TKilx(self, var1, 13635, 13644);
        for ((var3 = 0); (var3 < TCBManajer_pushButtonCounter); (++var3)) {
            {
            (var16 = TCBManajer__TaskMake(self, var1, 623, 13635));
            (var16->_work[2] = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + (((var3 << 2) + 1) * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + (((var3 << 2) + 1) * 2))] & 255)))));
            (var16->_work[3] = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + ((((var3 << 2) + 1) + 1) * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + ((((var3 << 2) + 1) + 1) * 2))] & 255)))));
            (var16->_work[4] = (((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + ((((var3 << 2) + 1) + 2) * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + ((((var3 << 2) + 1) + 2) * 2))] & 255)))) + 1));
            (var16->_work[5] = ((int16_t)((((self->pGameData->piGameData[(((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + ((((var3 << 2) + 1) + 3) * 2)) + 1)] & 255) << 8) | (self->pGameData->piGameData[((self->pGameData->piGameDataPos[156] + ((var4 * 2) * self->pGameData->piGameDataXSize[156])) + ((((var3 << 2) + 1) + 3) * 2))] & 255)))));
            (var16->_work[6] = (var3 + 3));
            (var16->_work[7] = 0);
            if ((self->pGameData->piGameData[((self->pGameData->piGameDataPos[148] + (TCBManajer_tcbNow->_work[12] * self->pGameData->piGameDataXSize[148])) + var2)] > 0)) {
                {
                (var16->_work[7] = 1);
                }
            }
            (var11 = TCBManajer_tcbNow->_work);
            (var10002 = (var11[12]++));
            }
        }
        (TCBManajer_tcbNow->md = 622);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 622:
        if ((TCBManajer_pushButtonCounter <= 0)) {
            {
            (TCBManajer_tcbNow->md = 620);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 623:
        TCBManajer__TLoop(self, var1, TCBManajer_tcbNow->_work[4], 624);
        break;
    case 624:
        (var2 = (TCBManajer_tcbNow->prio + TCBManajer_tcbNow->_work[6]));
        (var3 = TCBManajer_tcbNow->_work[2]);
        (var4 = TCBManajer_tcbNow->_work[3]);
        TCBManajer__TKilx(self, var1, var2, var2);
        if ((TCBManajer_tcbNow->_work[7] == 0)) {
            {
            TCBManajer_CreatePanelSingle(self, var1, var2, 5, 278, 12298, 0, var3, var4);
            }
        } else {
            {
            TCBManajer_CreatePanelSingle(self, var1, var2, 5, 358, 12298, 0, var3, var4);
            }
        }
        (TCBManajer_tcbNow->md = 625);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 625:
        (var3 = TCBManajer_iPlayerNo);
        (var6 = (TCBManajer_tcbNow->prio + TCBManajer_tcbNow->_work[6]));
        (var4 = TCBManajer_tcbNow->_work[2]);
        (var5 = TCBManajer_tcbNow->_work[3]);
        (var11 = TCBManajer_tcbNow->_work);
        (var10002 = (var11[5]--));
<<<<<<< HEAD
        /* PSP: confronto de botoes pelo controle. Botao normal (+1) = X ou QUADRADO; botao especial (+2) = BOLA ou TRIANGULO.
         * Cada apertada acerta so um botao (o mais antigo na tela); o toque na tela continua valendo. */
        uint32_t padHit = AP_padConsume((TCBManajer_tcbNow->_work[7] == 0) ? (AP_PAD_CROSS | AP_PAD_SQUARE) : (AP_PAD_CIRCLE | AP_PAD_TRIANGLE));
        for ((var2 = 0); (var2 < 5); (++var2)) {
            {
            if ((padHit != 0) || ((((((TCBManajer_TouchesStatus[var2] != 0) && (TCBManajer_TouchesXPos[var2] >= var4)) && (TCBManajer_TouchesXPos[var2] <= (var4 + 64))) && (TCBManajer_TouchesYPos[var2] >= var5)) && (TCBManajer_TouchesYPos[var2] <= (var5 + 64))))) {
=======
        bool padHit = Utility_panelHit(TCBManajer_tcbNow->_work[7]);   /* botao de ataque = painel verde, de ki = vermelho; o toque na tela continua valendo */
        for ((var2 = 0); (var2 < 5); (++var2)) {
            {
            if (padHit || ((((((TCBManajer_TouchesStatus[var2] != 0) && (TCBManajer_TouchesXPos[var2] >= var4)) && (TCBManajer_TouchesXPos[var2] <= (var4 + 64))) && (TCBManajer_TouchesYPos[var2] >= var5)) && (TCBManajer_TouchesYPos[var2] <= (var5 + 64))))) {
>>>>>>> deec5fe (commit)
                {
                if ((TCBManajer_tcbNow->_work[7] == 0)) {
                    {
                    (var11 = TCBManajer_iPushCounter);
                    (var10002 = (var11[var3]++));
                    }
                } else {
                    {
                    (var11 = TCBManajer_iPushCounter);
                    (var11[var3] += 2);
                    }
                }
                TCBManajer__TKilx(self, var1, var6, var6);
                if ((TCBManajer_tcbNow->_work[7] == 0)) {
                    {
                    TCBManajer_CreatePanelSingle(self, var1, var6, 5, 279, 12298, 0, var4, var5);
                    }
                } else {
                    {
                    TCBManajer_CreatePanelSingle(self, var1, var6, 5, 402, 12298, 0, var4, var5);
                    }
                }
                (TCBManajer_tcbNow->md = 626);
                (TCBManajer_tcbNow->lp = 0);
                return;
                }
            }
            }
        }
        if ((TCBManajer_tcbNow->_work[5] < 0)) {
            {
            TCBManajer__TKilx(self, var1, var6, var6);
            (TCBManajer_tcbNow->md = 627);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 626:
        TCBManajer__TLoop(self, var1, 20, 627);
        break;
    case 627:
        (var2 = (TCBManajer_tcbNow->prio + TCBManajer_tcbNow->_work[6]));
        TCBManajer__TKilx(self, var1, var2, var2);
        (--TCBManajer_pushButtonCounter);
        TCBManajer__TKill(self, var1);
    }
}
