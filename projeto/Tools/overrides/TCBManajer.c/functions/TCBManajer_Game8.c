void TCBManajer_Game8(TCBManajer *self, GlobalWork * var1, int32_t var2) {
    int32_t var3;
    int32_t var4;
    int8_t var5;
    int32_t var7;
    int32_t var8;
    int32_t * var18;
    int32_t var10002;
    int8_t var24;
    int32_t var27;
    int8_t var32;
    int32_t var35;
    int32_t var36;
    switch (var2) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 35:
        break;
    case 26:
        TCBManajer__SetAct(self, var1, 65536, 0);
        TCBManajer__SetObj(self, var1, TCBManajer_tcbNow->_work[10]);
        (TCBManajer_tcbNow->md = 27);
        (TCBManajer_tcbNow->lp = 0);
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 27:
        (TCBManajer_objExec->Work[6] = 0);
        break;
    case 28:
        (TCBManajer__screeneffect[0] = 0);
        (TCBManajer__screeneffect[1] = 0);
        (TCBManajer__screeneffect[2] = 0);
        (TCBManajer__screeneffect[3] = 100);
        (TCBManajer__screeneffect[4] = 100);
        (TCBManajer__screeneffect[5] = 100);
        (TCBManajer__screenoffect_frame[0] = 0);
        (TCBManajer__screenoffect_frame[1] = 0);
        (TCBManajer__screenoffect_frame[2] = 0);
        (TCBManajer__screenoffect_frame[3] = 100);
        (TCBManajer__screenoffect_frame[4] = 100);
        (TCBManajer__screenoffect_frame[5] = 100);
        (TCBManajer_tcbNow->_work[0] = 0);
        (TCBManajer_tcbNow->_work[1] = 0);
        (TCBManajer_tcbNow->_work[2] = 0);
        (TCBManajer_tcbNow->_work[3] = 12800);
        (TCBManajer_tcbNow->_work[4] = 12800);
        (TCBManajer_tcbNow->_work[5] = 12800);
        (TCBManajer_tcbNow->_work[10] = 0);
        (TCBManajer_tcbNow->_work[11] = 0);
        (TCBManajer_tcbNow->_work[12] = 0);
        (TCBManajer_tcbNow->_work[13] = 100);
        (TCBManajer_tcbNow->_work[14] = 100);
        (TCBManajer_tcbNow->_work[15] = 100);
        (TCBManajer__screeneffect[0] = 0);
        (TCBManajer__screeneffect[1] = 0);
        (TCBManajer__screeneffect[2] = 0);
        (TCBManajer__screeneffect[3] = 100);
        (TCBManajer__screeneffect[4] = 100);
        (TCBManajer__screeneffect[5] = 100);
        (TCBManajer_iCameraLock = (-1));
        (TCBManajer_tcbNow->md = 29);
        (TCBManajer_tcbNow->lp = 0);
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 29:
        if (((((TCBManajer_tcbPlayer[0] != NULL) && (TCBManajer_tcbPlayer[1] != NULL)) && (TCBManajer_tcbPlayer[0]->obj != NULL)) && (TCBManajer_tcbPlayer[1]->obj != NULL))) {
            {
            (var27 = (TCBManajer_tcbPlayer[0]->obj->x >> 16));
            (var4 = (TCBManajer_tcbPlayer[0]->obj->y >> 16));
            int32_t var30 = (TCBManajer_tcbPlayer[1]->obj->x >> 16);
            (var2 = (TCBManajer_tcbPlayer[1]->obj->y >> 16));
            (var3 = TCBManajer_tcbPlayer[1]->obj->wActFlag);
            (var3 = ((int32_t)(TCBManajer_sqrt2(self, ((int64_t)((((var30 - var27) * (var30 - var27)) + ((var2 - var4) * (var2 - var4)))))))));
            (var32 = 12);
            if ((TCBManajer_iCameraLock >= 0)) {
                {
                switch (TCBManajer_iCameraLock) {
                case 0:
                case 1:
                    (TCBManajer_iActionZoomFrame = 0);
                    (TCBManajer_iActionZoomW = 100);
                    (TCBManajer_iActionZoomH = 100);
                    (TCBManajer__screeneffect[3] = 200);
                    (TCBManajer__screeneffect[4] = 200);
                    int8_t var38;
                    if ((TCBManajer_iCameraLock == 0)) {
                        {
                        (var3 = (160 - var4));
                        if ((var27 > var30)) {
                            {
                            (var38 = (-40));
                            }
                        } else {
                            {
                            (var38 = 40);
                            }
                        }
                        (var4 = ((240 - var27) + var38));
                        (var2 = var3);
                        (var3 = var4);
                        }
                    } else {
                        {
                        (var4 = (160 - var2));
                        if ((var30 > var27)) {
                            {
                            (var38 = (-40));
                            }
                        } else {
                            {
                            (var38 = 40);
                            }
                        }
                        (var3 = ((240 - var30) + var38));
                        (var2 = var4);
                        }
                    }
                    (TCBManajer__screeneffect[0] = ((var3 * 2) + 0));
                    (TCBManajer__screeneffect[1] = ((-(var2 + 48)) * 2));
                    (var2 = 4);
                    break;
                case 3:
                    (TCBManajer__screeneffect[0] = 0);
                    (TCBManajer__screeneffect[1] = 0);
                    (TCBManajer__screeneffect[3] = 140);
                    (TCBManajer__screeneffect[4] = 140);
                    (var2 = 30);
                    break;
                case 4:
                    (TCBManajer__screeneffect[0] = 0);
                    (TCBManajer__screeneffect[1] = 0);
                    (TCBManajer__screeneffect[2] = 0);
                    (TCBManajer__screeneffect[3] = 100);
                    (TCBManajer__screeneffect[4] = 100);
                    (TCBManajer__screeneffect[5] = 100);
                    (var2 = 1);
                    break;
                case 5:
                    (TCBManajer__screeneffect[0] = 0);
                    (TCBManajer__screeneffect[1] = 0);
                    (TCBManajer__screeneffect[3] = 150);
                    (TCBManajer__screeneffect[4] = 150);
                    (var2 = 4);
                    break;
                case 6:
                    (TCBManajer__screeneffect[0] = 0);
                    (TCBManajer__screeneffect[1] = 0);
                    (TCBManajer__screeneffect[3] = 140);
                    (TCBManajer__screeneffect[4] = 140);
                    (var2 = 1);
                    break;
                case 255:
                    (var2 = var32);
                    if (((TCBManajer_iEventStatus & 1) == 0)) {
                        {
                        (var2 = var32);
                        if ((TCBManajer_tcbPlayer[0]->md == 864)) {
                            {
                            (var2 = var32);
                            if ((TCBManajer_tcbPlayer[1]->md == 864)) {
                                {
                                (TCBManajer_iCameraLock = (-1));
                                (var2 = var32);
                                }
                            }
                            }
                        }
                        }
                    }
                    break;
                default:
                    (var2 = var32);
                }
                (TCBManajer_iCameraLock = 255);
                }
            } else if ((TCBManajer_iActionZoomFrame > 0)) {
                {
                {
                if ((TCBManajer_iActionZoomW == 100)) {
                    {
                    (var2 = var32);
                    if ((TCBManajer_iActionZoomH == 100)) {
                        {
                        goto J2C_BRK_1;
                        }
                    }
                    }
                }
                (TCBManajer__screeneffect[0] = (240 - (TCBManajer_iActionZoomX >> 16)));
                (TCBManajer__screeneffect[1] = (-(160 - (TCBManajer_iActionZoomY >> 16))));
                (TCBManajer__screeneffect[0] = (((TCBManajer__screeneffect[0] * TCBManajer_iActionZoomW) / 100) + 0));
                (TCBManajer__screeneffect[1] = ((TCBManajer__screeneffect[1] * TCBManajer_iActionZoomH) / 100));
                (TCBManajer__screeneffect[3] = TCBManajer_iActionZoomW);
                (TCBManajer__screeneffect[4] = TCBManajer_iActionZoomH);
                (var2 = TCBManajer_iActionZoomFrame);
                (TCBManajer_iActionZoomFrame = 0);
                (TCBManajer_iActionZoomW = 100);
                (TCBManajer_iActionZoomH = 100);
                }
                J2C_BRK_1:;
                }
            } else {
                {
                (var30 = fabs((var30 - var27)));
                (var2 = fabs((var2 - var4)));
                if (((var30 <= 320) && (var2 <= 200))) {
                    {
                    (TCBManajer__screeneffect[0] = Utility_setZoomIn()[0]);
                    (TCBManajer__screeneffect[1] = Utility_setZoomIn()[1]);
                    (TCBManajer__screeneffect[2] = Utility_setZoomIn()[2]);
                    (TCBManajer__screeneffect[3] = Utility_setZoomIn()[3]);
                    (TCBManajer__screeneffect[4] = Utility_setZoomIn()[4]);
                    (TCBManajer__screeneffect[5] = Utility_setZoomIn()[5]);
                    (var2 = var32);
                    }
                } else {
                    {
                    (TCBManajer__screeneffect[0] = Utility_setZoomOut()[0]);
                    (TCBManajer__screeneffect[1] = Utility_setZoomOut()[1]);
                    (TCBManajer__screeneffect[2] = Utility_setZoomOut()[2]);
                    (TCBManajer__screeneffect[3] = Utility_setZoomOut()[3]);
                    (TCBManajer__screeneffect[4] = Utility_setZoomOut()[4]);
                    (TCBManajer__screeneffect[5] = Utility_setZoomOut()[5]);
                    (var2 = 16);
                    }
                }
                }
            }
            if (((((((TCBManajer_tcbNow->_work[10] != TCBManajer__screeneffect[0]) || (TCBManajer_tcbNow->_work[11] != TCBManajer__screeneffect[1])) || (TCBManajer_tcbNow->_work[12] != TCBManajer__screeneffect[2])) || (TCBManajer_tcbNow->_work[13] != TCBManajer__screeneffect[3])) || (TCBManajer_tcbNow->_work[14] != TCBManajer__screeneffect[4])) || (TCBManajer_tcbNow->_work[15] != TCBManajer__screeneffect[5]))) {
                {
                (TCBManajer_tcbNow->_work[10] = TCBManajer__screeneffect[0]);
                (TCBManajer_tcbNow->_work[11] = TCBManajer__screeneffect[1]);
                (TCBManajer_tcbNow->_work[12] = TCBManajer__screeneffect[2]);
                (TCBManajer_tcbNow->_work[13] = TCBManajer__screeneffect[3]);
                (TCBManajer_tcbNow->_work[14] = TCBManajer__screeneffect[4]);
                (TCBManajer_tcbNow->_work[15] = TCBManajer__screeneffect[5]);
                (TCBManajer_tcbNow->_work[16] = (((TCBManajer__screeneffect[0] << 7) - TCBManajer_tcbNow->_work[0]) / var2));
                (TCBManajer_tcbNow->_work[17] = (((TCBManajer__screeneffect[1] << 7) - TCBManajer_tcbNow->_work[1]) / var2));
                (TCBManajer_tcbNow->_work[18] = (((TCBManajer__screeneffect[2] << 7) - TCBManajer_tcbNow->_work[2]) / var2));
                (TCBManajer_tcbNow->_work[19] = (((TCBManajer__screeneffect[3] << 7) - TCBManajer_tcbNow->_work[3]) / var2));
                (TCBManajer_tcbNow->_work[20] = (((TCBManajer__screeneffect[4] << 7) - TCBManajer_tcbNow->_work[4]) / var2));
                (TCBManajer_tcbNow->_work[21] = (((TCBManajer__screeneffect[5] << 7) - TCBManajer_tcbNow->_work[5]) / var2));
                (TCBManajer_tcbNow->_work[22] = var2);
                }
            }
            if ((TCBManajer_tcbNow->_work[22] != 0)) {
                {
                (var18 = TCBManajer_tcbNow->_work);
                (var10002 = (var18[22]--));
                if ((TCBManajer_tcbNow->_work[22] == 0)) {
                    {
                    (TCBManajer_tcbNow->_work[0] = (TCBManajer_tcbNow->_work[10] << 7));
                    (TCBManajer_tcbNow->_work[1] = (TCBManajer_tcbNow->_work[11] << 7));
                    (TCBManajer_tcbNow->_work[2] = (TCBManajer_tcbNow->_work[12] << 7));
                    (TCBManajer_tcbNow->_work[3] = (TCBManajer_tcbNow->_work[13] << 7));
                    (TCBManajer_tcbNow->_work[4] = (TCBManajer_tcbNow->_work[14] << 7));
                    (TCBManajer_tcbNow->_work[5] = (TCBManajer_tcbNow->_work[15] << 7));
                    (TCBManajer_iActionZoomFrame = 0);
                    }
                } else {
                    {
                    (var18 = TCBManajer_tcbNow->_work);
                    (var18[0] += TCBManajer_tcbNow->_work[16]);
                    (var18 = TCBManajer_tcbNow->_work);
                    (var18[1] += TCBManajer_tcbNow->_work[17]);
                    (var18 = TCBManajer_tcbNow->_work);
                    (var18[2] += TCBManajer_tcbNow->_work[18]);
                    (var18 = TCBManajer_tcbNow->_work);
                    (var18[3] += TCBManajer_tcbNow->_work[19]);
                    (var18 = TCBManajer_tcbNow->_work);
                    (var18[4] += TCBManajer_tcbNow->_work[20]);
                    (var18 = TCBManajer_tcbNow->_work);
                    (var18[5] += TCBManajer_tcbNow->_work[21]);
                    }
                }
                }
            }
            (TCBManajer__screenoffect_frame[0] = (TCBManajer_tcbNow->_work[0] >> 7));
            (TCBManajer__screenoffect_frame[1] = (TCBManajer_tcbNow->_work[1] >> 7));
            (TCBManajer__screenoffect_frame[2] = (TCBManajer_tcbNow->_work[2] >> 7));
            (TCBManajer__screenoffect_frame[3] = (TCBManajer_tcbNow->_work[3] >> 7));
            (TCBManajer__screenoffect_frame[4] = (TCBManajer_tcbNow->_work[4] >> 7));
            (TCBManajer__screenoffect_frame[5] = (TCBManajer_tcbNow->_work[5] >> 7));
            }
        }
        break;
    case 30:
        TCBManajer__SetAct(self, var1, 65536, 0);
        TCBManajer__SetObj(self, var1, TCBManajer_tcbNow->_work[10]);
        (TCBManajer_objExec->Work[0] = 0);
        (TCBManajer_objExec->Work[1] = 0);
        (TCBManajer_objExec->Work[2] = 0);
        (TCBManajer_objExec->Work[3] = 100);
        (TCBManajer_objExec->Work[4] = 100);
        (TCBManajer_objExec->Work[5] = 100);
        (TCBManajer_tcbNow->md = 31);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 31:
        if (((((TCBManajer_tcbPlayer[0] != NULL) && (TCBManajer_tcbPlayer[1] != NULL)) && (TCBManajer_tcbPlayer[0]->obj != NULL)) && (TCBManajer_tcbPlayer[1]->obj != NULL))) {
            {
            if ((TCBManajer__cameraPrio == 0)) {
                {
                TCBManajer__SetObj(self, var1, 9);
                }
            }
            if ((((((((((TCBManajer_tcbPlayer[0]->obj->ano == 61) || (TCBManajer_tcbPlayer[0]->obj->ano == 62)) || (TCBManajer_tcbPlayer[1]->obj->ano == 61)) || (TCBManajer_tcbPlayer[1]->obj->ano == 62)) || (TCBManajer_tcbPlayer[0]->obj->ano == 51)) || (TCBManajer_tcbPlayer[1]->obj->ano == 51)) || (TCBManajer_tcbPlayer[0]->obj->ano == 260)) || (TCBManajer_tcbPlayer[1]->obj->ano == 260)) || (TCBManajer__cameraPrio != 0))) {
                {
                if ((TCBManajer__cameraPrio == 3)) {
                    {
                    (var3 = (TCBManajer_tcbPlayer[0]->obj->prio - TCBManajer_tcbPlayer[0]->obj->iActPrio));
                    (var2 = (TCBManajer_tcbPlayer[1]->obj->prio - TCBManajer_tcbPlayer[1]->obj->iActPrio));
                    if ((var3 <= var2)) {
                        {
                        (var2 = var3);
                        }
                    }
                    TCBManajer__SetObj(self, var1, (var2 - 1));
                    }
                } else if ((TCBManajer__cameraPrio == 2)) {
                    {
                    TCBManajer__SetObj(self, var1, 204);
                    }
                } else {
                    {
                    (var3 = (TCBManajer_tcbPlayer[0]->obj->prio - TCBManajer_tcbPlayer[0]->obj->iActPrio));
                    (var2 = (TCBManajer_tcbPlayer[1]->obj->prio - TCBManajer_tcbPlayer[1]->obj->iActPrio));
                    if ((var3 <= var2)) {
                        {
                        (var2 = var3);
                        }
                    }
                    TCBManajer__SetObj(self, var1, (var2 - 3));
                    }
                }
                }
            }
            (TCBManajer_objExec->Work[0] = TCBManajer__screenoffect_frame[0]);
            (TCBManajer_objExec->Work[1] = TCBManajer__screenoffect_frame[1]);
            (TCBManajer_objExec->Work[2] = TCBManajer__screenoffect_frame[2]);
            (TCBManajer_objExec->Work[3] = TCBManajer__screenoffect_frame[3]);
            (TCBManajer_objExec->Work[4] = TCBManajer__screenoffect_frame[4]);
            (TCBManajer_objExec->Work[5] = TCBManajer__screenoffect_frame[5]);
            (TCBManajer_objExec->Work[6] = 1);
            }
        }
        break;
    case 32:
        (TCBManajer_tcbNow->_work[1] = 0);
        (TCBManajer_tcbNow->md = 33);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 33:
        (var7 = (TCBManajer_tcbNow->prio + 1));
        int32_t var34 = TCBManajer_tcbNow->_work[2];
        (var8 = TCBManajer_tcbNow->_work[3]);
        if (((((TCBManajer_tcbPlayer[var34] != NULL) && (TCBManajer_tcbPlayer[var8] != NULL)) && (TCBManajer_tcbPlayer[var34]->obj != NULL)) && (TCBManajer_tcbPlayer[var8]->obj != NULL))) {
            {
            (var2 = (TCBManajer_tcbPlayer[var34]->obj->x >> 16));
            (var3 = (TCBManajer_tcbPlayer[var34]->obj->y >> 16));
            int32_t var31 = (TCBManajer_tcbPlayer[var8]->obj->x >> 16);
            (var27 = (TCBManajer_tcbPlayer[var8]->obj->y >> 16));
            (var2 = fabs((var2 - var31)));
            fabs((var3 - var27));
            (var36 = TCBManajer_tcbPlayer[var8]->obj->prio);
            (var35 = TCBManajer_tcbPlayer[var8]->obj->iActPrio);
            (TCBManajer__commandButtonTmp = 0);
            (var32 = 0);
            (var5 = 0);
            if ((((TCBManajer_tcbPlayer[var34]->obj->ano != 10) && (TCBManajer_tcbPlayer[var34]->obj->ano != 11)) && (TCBManajer_tcbPlayer[var34]->obj->ano != 12))) {
                {
                if (TCBManajer_PlayerAir[var34]) {
                    {
                    (var32 = 80);
                    }
                }
                }
            } else {
                {
                (var32 = 40);
                }
            }
            if ((var2 >= 80)) {
                {
                if ((var2 < 160)) {
                    {
                    {
                    (TCBManajer_tcbNow->_work[1] = 0);
                    if ((TCBManajer_iMissionJoyFillter != 0)) {
                        {
                        (var2 = var32);
                        (var24 = var5);
                        if ((TCBManajer_iMissionJoyFillter != 2)) {
                            {
                            goto J2C_BRK_2;
                            }
                        }
                        }
                    }
                    (var2 = TCBManajer_CPURand[0]);
                    (var2 = (var32 + 5));
                    (var24 = var5);
                    }
                    J2C_BRK_2:;
                    }
                } else if ((var2 < 320)) {
                    {
                    {
                    (TCBManajer_tcbNow->_work[1] = 1);
                    (var5 = 1);
                    if ((TCBManajer_iMissionJoyFillter != 0)) {
                        {
                        (var2 = var32);
                        (var24 = var5);
                        if ((TCBManajer_iMissionJoyFillter != 3)) {
                            {
                            goto J2C_BRK_3;
                            }
                        }
                        }
                    }
                    (var2 = TCBManajer_CPURand[0]);
                    (var2 = (var32 + 10));
                    (var24 = var5);
                    }
                    J2C_BRK_3:;
                    }
                } else {
                    {
                    {
                    (TCBManajer_tcbNow->_work[1] = 2);
                    (var5 = 2);
                    if (((TCBManajer_iMissionJoyFillter != 0) && (TCBManajer_iMissionJoyFillter != 5))) {
                        {
                        (var2 = var32);
                        (var24 = var5);
                        if ((TCBManajer_iMissionJoyFillter != 6)) {
                            {
                            goto J2C_BRK_4;
                            }
                        }
                        }
                    }
                    if ((100 <= TCBManajer_Synchro[var34])) {
                        {
                        (TCBManajer_tcbNow->_work[1] = 3);
                        }
                    } else {
                        {
                        (var2 = TCBManajer_CPURand[0]);
                        }
                    }
                    (var2 = (var32 + 15));
                    (var24 = var5);
                    }
                    J2C_BRK_4:;
                    }
                }
                }
            } else {
                {
                if (((TCBManajer_iMissionJoyFillter == 0) || (TCBManajer_iMissionJoyFillter == 1))) {
                    {
                    (var2 = TCBManajer_CPURand[0]);
                    }
                }
                (TCBManajer_tcbNow->_work[1] = 0);
                (var24 = var5);
                (var2 = var32);
                }
            }
            (var3 = var2);
            if ((TCBManajer_Synchro[var34] >= 100)) {
                {
                (var3 = (var2 + 20));
                }
            }
            (TCBManajer__commandButtonTmp = var3);
            TCBManajer__TKilx(self, var1, var7, var7);
            if (((((((TCBManajer_iMarkVisible != 1) && (TCBManajer_tcbPlayer[var8]->obj->ano != 28)) && ((TCBManajer_iEventStatus & 1795) == 0)) && (TCBManajer_Life[0] > 0)) && (TCBManajer_Life[1] > 0)) && (TCBManajer_tcbNow->_work[1] >= 0))) {
                {
                TCBManajer_CreatePanelSingle(self, var1, var7, 5, (TCBManajer_tcbNow->_work[1] + 212), ((var36 - var35) + 2), 0, var31, var27);
                if ((TCBManajer_tcbNow->_work[1] > 2)) {
                    {
                    (TCBManajer_tcbNow->_work[1] = 2);
                    }
                }
                TCBManajer_CreatePanelSingle(self, var1, var7, 5, (var24 + 132), 302, 0, 240, 280);
                }
            }
            }
        }
        break;
    case 34:
        TCBManajer__SetAct(self, var1, 131072, 0);
        TCBManajer__SetObj(self, var1, TCBManajer_tcbNow->_work[0]);
        (TCBManajer_objExec->x = TCBManajer_tcbNow->_work[1]);
        (TCBManajer_objExec->y = TCBManajer_tcbNow->_work[2]);
        (TCBManajer_objExec->Work[0] = TCBManajer_tcbNow->_work[3]);
        (TCBManajer_objExec->Work[1] = TCBManajer_tcbNow->_work[4]);
        (TCBManajer_objExec->Work[2] = TCBManajer_tcbNow->_work[5]);
        (TCBManajer_objExec->Work[3] = TCBManajer_tcbNow->_work[6]);
        (TCBManajer_objExec->Work[4] = TCBManajer_tcbNow->_work[8]);
        if ((TCBManajer_tcbNow->_work[7] == 1)) {
            {
            (TCBManajer_objExec->iGlobalAlpha = 1);
            (TCBManajer_tcbNow->md = 36);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else if ((TCBManajer_tcbNow->_work[7] == 2)) {
            {
            (TCBManajer_objExec->iGlobalAlpha = 254);
            (TCBManajer_tcbNow->md = 36);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_objExec->iGlobalAlpha = 255);
            (TCBManajer_tcbNow->md = 35);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 36:
        ;
        ObjReq * var19;
        if ((TCBManajer_tcbNow->_work[7] == 1)) {
            {
            (var19 = TCBManajer_objExec);
            (var19->iGlobalAlpha += 24);
            if ((TCBManajer_objExec->iGlobalAlpha >= 255)) {
                {
                (TCBManajer_tcbNow->md = 35);
                (TCBManajer_tcbNow->lp = 0);
                (TCBManajer_objExec->iGlobalAlpha = 255);
                }
            }
            }
        } else if ((TCBManajer_tcbNow->_work[7] == 2)) {
            {
            (var19 = TCBManajer_objExec);
            (var19->iGlobalAlpha -= 24);
            if ((TCBManajer_objExec->iGlobalAlpha <= 0)) {
                {
                (TCBManajer_tcbNow->md = 35);
                (TCBManajer_tcbNow->lp = 0);
                (TCBManajer_objExec->iGlobalAlpha = 0);
                }
            }
            }
        }
        break;
    case 37:
        Controller_Init(self->controller);
        for ((var2 = 0); (var2 < 10); (++var2)) {
            {
            (self->padID[var2] = (-1));
            (TCBManajer_iGamePadWork[var2] = 0);
            }
        }
        if ((TCBManajer_iControlType[TCBManajer_iPlayerNo] != 2)) {
            {
            (self->padID[0] = Controller_AddPad(self->controller, Config_getJoy(), 237, 230, 0, 1, 0));
            (self->padID[1] = Controller_AddPad(self->controller, Config_getButtons(), 268, 48, 0, 4, 16640));
            (TCBManajer_iGamePadWork[0] = (-1));
            (TCBManajer_iGamePadWork[1] = (-1));
            if ((TCBManajer_iControlType[TCBManajer_iPlayerNo] == 1)) {
                {
                (self->padID[2] = Controller_AddPad(self->controller, 340, 268, 48, 0, 4, 1048576));
                (self->padID[3] = Controller_AddPad(self->controller, 380, 218, 48, 0, 4, 2097152));
                (self->padID[4] = Controller_AddPad(self->controller, 440, 188, 48, 0, 4, 4194304));
                (TCBManajer_iGamePadWork[2] = (-1));
                (TCBManajer_iGamePadWork[3] = (-1));
                (TCBManajer_iGamePadWork[4] = (-1));
                (self->padID[5] = Controller_AddPad(self->controller, 440, 128, 48, 0, 4, 8388608));
                (TCBManajer_iGamePadWork[5] = (-1));
                }
            }
            }
        }
        if ((TCBManajer_tcbNow->_work[1] == 0)) {
            {
            (self->padID[6] = Controller_AddPad(self->controller, 60, 40, 108, 0, 4, 553648128));
            }
        } else {
            {
            (self->padID[6] = Controller_AddPad(self->controller, 420, 40, 108, 0, 4, 553648128));
            }
        }
        (TCBManajer_iGamePadWork[6] = (-1));
        (TCBManajer_bBTSendGo = true);
        (TCBManajer_iBTJoyCount = 30);
        (TCBManajer_iJoyBufCount = 0);
        (TCBManajer__commandButtonTmp2[0] = 0);
        (TCBManajer__commandButtonTmp2[1] = 0);
        (TCBManajer__commandButtonTmp2[2] = 0);
        if ((TCBManajer_iPlayMode != 8)) {
            {
            (TCBManajer_bBTSend = false);
            (TCBManajer_bBTRevOK = false);
            (TCBManajer_bBTDataSetOK = false);
            }
        }
        (TCBManajer_tcbNow->md = 38);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 38:
        ;
        /* J2C_REVIEW: try/catch aproximado */
        int32_t var13 = TCBManajer_tcbNow->_work[1];
        int32_t var14 = (1 - var13);
        int32_t * var17 = J2C_NEWARR(int32_t, 3);
        (var3 = (TCBManajer_tcbNow->prio + 1));
        (var8 = TCBManajer_tcbNow->_work[0]);
        (var17[0] = Controller_GetKey(self->controller, self->padID[0], 2));
        (var5 = 0);
        int8_t var12 = 0;
        int8_t var11 = 0;
        int16_t var6 = 0;
        int8_t var10 = 0;
        int8_t var9 = 0;
        if ((!TCBManajer_bPause)) {
            {
            if (((((((((TCBManajer_TouchesXPos[0] > 220) && (TCBManajer_TouchesXPos[0] < 260)) && (TCBManajer_TouchesYPos[0] > 0)) && (TCBManajer_TouchesYPos[0] < 60)) && (TCBManajer_TouchesStatus[0] != 0)) || TCBManajer_gpStartEdge) && (TCBManajer_iPlayMode != 8)) && TCBManajer_bGameStart)) {
                {
                (TCBManajer_bPause = true);
                (TCBManajer_bTaskSkip = true);
                }
            } else if (TCBManajer_bResume) {
                {
                TCBManajer_CreateGamepad(self, var1, var13);
                }
            } else {
                {
                int8_t var20;
                if (((TCBManajer_iMarkVisible != 1) && TCBManajer_bGameStart)) {
                    {
                    if (((TCBManajer_iControlType[TCBManajer_iPlayerNo] != 2) && (TCBManajer_iGamePadWork[self->padID[0]] != var17[0]))) {
                        {
                        TCBManajer__TKilx(self, var1, var3, var3);
                        (var4 = Controller_GetX(self->controller, self->padID[0]));
                        (var2 = Controller_GetY(self->controller, self->padID[0]));
                        (TCBManajer_iGamePadWork[self->padID[0]] = var17[0]);
                        if ((!TCBManajer_useGP)) {
                            (TCBManajer_useGP = true);
                        }
                        if (Utility_useM) {
                            (Utility_useM = false);
                        }
                        if (((!Utility_HideGamepad()) && (!TCBManajer_gamepadInputActive))) {
                            {
                            if ((((var17[0] & 1) != 0) && ((var17[0] & 4) != 0))) {
                                {
                                TCBManajer_CreatePanelSingle(self, var1, var3, 5, 208, var8, 0, var4, var2);
                                }
                            } else if ((((var17[0] & 1) != 0) && ((var17[0] & 8) != 0))) {
                                {
                                TCBManajer_CreatePanelSingle(self, var1, var3, 5, 202, var8, 0, var4, var2);
                                }
                            } else if ((((var17[0] & 2) != 0) && ((var17[0] & 4) != 0))) {
                                {
                                TCBManajer_CreatePanelSingle(self, var1, var3, 5, 206, var8, 0, var4, var2);
                                }
                            } else if ((((var17[0] & 2) != 0) && ((var17[0] & 8) != 0))) {
                                {
                                TCBManajer_CreatePanelSingle(self, var1, var3, 5, 204, var8, 0, var4, var2);
                                }
                            } else if (((var17[0] & 1) != 0)) {
                                {
                                TCBManajer_CreatePanelSingle(self, var1, var3, 5, 201, var8, 0, var4, var2);
                                }
                            } else if (((var17[0] & 2) != 0)) {
                                {
                                TCBManajer_CreatePanelSingle(self, var1, var3, 5, 205, var8, 0, var4, var2);
                                }
                            } else if (((var17[0] & 4) != 0)) {
                                {
                                TCBManajer_CreatePanelSingle(self, var1, var3, 5, 207, var8, 0, var4, var2);
                                }
                            } else if (((var17[0] & 8) != 0)) {
                                {
                                TCBManajer_CreatePanelSingle(self, var1, var3, 5, 203, var8, 0, var4, var2);
                                }
                            } else {
                                {
                                TCBManajer_CreatePanelSingle(self, var1, var3, 5, 200, var8, 0, Config_getJoy2(), var2);
                                }
                            }
                            }
                        }
                        }
                    }
                    (var20 = 0);
                    if ((TCBManajer_iControlType[TCBManajer_iPlayerNo] == 2)) {
                        {
                        (var20 = 5);
                        }
                    }
                    (var4 = var20);
                    (var2 = var3);
                    while (true) {
                        {
                        int32_t var15;
                        int16_t var23;
                        if ((var4 >= 7)) {
                            {
                            (var20 = var12);
                            (var7 = var10);
                            (var8 = var9);
                            if ((TCBManajer_iControlType[TCBManajer_iPlayerNo] != 2)) {
                                {
                                break;
                                }
                            }
                            (var2 = Controller_GetKey(self->controller, self->padID[6], 0));
                            int16_t var26 = var11;
                            (var24 = var5);
                            if ((!TCBManajer_AICtrl[var13])) {
                                {
                                (var26 = var11);
                                (var24 = var5);
                                if ((TCBManajer_PlayerAttack[var13] == 0)) {
                                    {
                                    (var26 = var11);
                                    (var24 = var5);
                                    if ((var2 != 0)) {
                                        {
                                        if ((!TCBManajer_AngryOn[var13])) {
                                            {
                                            (var26 = var11);
                                            (var24 = var5);
                                            if ((TCBManajer_Angry[var13] >= 100)) {
                                                {
                                                (var24 = 18);
                                                (var26 = 200);
                                                }
                                            }
                                            }
                                        } else {
                                            {
                                            (var26 = var11);
                                            (var24 = var5);
                                            if ((TCBManajer_Synchro[var13] >= 200)) {
                                                {
                                                (var24 = 18);
                                                (var26 = 201);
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
                            (var6 = var26);
                            (var20 = var24);
                            (var7 = var10);
                            (var8 = var9);
                            if ((TCBManajer_iMissionJoyFillter == 255)) {
                                {
                                break;
                                }
                            }
                            (var36 = (TCBManajer_tcbPlayer[var13]->obj->x >> 16));
                            (var35 = ((TCBManajer_tcbPlayer[var13]->obj->y >> 16) - 40));
                            (var8 = (TCBManajer_tcbPlayer[var14]->obj->x >> 16));
                            (var15 = ((TCBManajer_tcbPlayer[var14]->obj->y >> 16) - 40));
                            int16_t var25 = var26;
                            (var20 = var24);
                            if ((var24 == 0)) {
                                {
                                if ((!TCBManajer_AICtrl[var13])) {
                                    {
                                    (var27 = 0);
                                    while (true) {
                                        {
                                        (var25 = var26);
                                        (var20 = var24);
                                        if ((var27 >= 2)) {
                                            {
                                            break;
                                            }
                                        }
                                        if (((((((TCBManajer_TouchesXPosGame[var27] > (var8 - 48)) && (TCBManajer_TouchesXPosGame[var27] < (var8 + 48))) && (TCBManajer_TouchesYPosGame[var27] > (var15 - 48))) && (TCBManajer_TouchesYPosGame[var27] < (var15 + 48))) && (TCBManajer_TouchesStatus[var27] != 0)) && ((TCBManajer_PlayerAttack[var13] == 0) || (((TCBManajer_CancelTime[var13] > 0) && ((TCBManajer_PlayerState[var13] & 524288) == 0)) && ((TCBManajer_tcbPlayer[var13]->obj->wOptFlag & 512) != 0))))) {
                                            {
                                            (var25 = ((int16_t)((((self->ChrGameData[(var13 + 3)]->piGameData[(((self->ChrGameData[(var13 + 3)]->piGameDataPos[42] + ((TCBManajer__commandButtonTmp * 2) * self->ChrGameData[(var13 + 3)]->piGameDataXSize[42])) + 0) + 1)] << 8) & 0xff00) | self->ChrGameData[(var13 + 3)]->piGameData[((self->ChrGameData[(var13 + 3)]->piGameDataPos[42] + ((TCBManajer__commandButtonTmp * 2) * self->ChrGameData[(var13 + 3)]->piGameDataXSize[42])) + 0)]))));
                                            if ((var25 > 0)) {
                                                {
                                                (var20 = 1);
                                                (TCBManajer__commandButtonTmp2[0] = (TCBManajer__commandButtonTmp + 1));
                                                (TCBManajer__commandButtonTmp2[1] = 4);
                                                (TCBManajer__commandButtonTmp2[2] = 0);
                                                break;
                                                }
                                            }
                                            }
                                        }
                                        (++var27);
                                        }
                                    }
                                    }
                                } else {
                                    {
                                    (var25 = var26);
                                    (var20 = var24);
                                    if ((TCBManajer__commandButtonTmp2[1] > 0)) {
                                        {
                                        int16_t var28 = ((int16_t)((((self->ChrGameData[(var13 + 3)]->piGameData[(((self->ChrGameData[(var13 + 3)]->piGameDataPos[42] + ((TCBManajer__commandButtonTmp2[0] * 2) * self->ChrGameData[(var13 + 3)]->piGameDataXSize[42])) + 0) + 1)] << 8) & 0xff00) | self->ChrGameData[(var13 + 3)]->piGameData[((self->ChrGameData[(var13 + 3)]->piGameDataPos[42] + ((TCBManajer__commandButtonTmp2[0] * 2) * self->ChrGameData[(var13 + 3)]->piGameDataXSize[42])) + 0)])));
                                        (var23 = ((int16_t)((((self->ChrGameData[(var13 + 3)]->piGameData[(((self->ChrGameData[(var13 + 3)]->piGameDataPos[42] + ((TCBManajer__commandButtonTmp2[0] * 2) * self->ChrGameData[(var13 + 3)]->piGameDataXSize[42])) + 2) + 1)] << 8) & 0xff00) | self->ChrGameData[(var13 + 3)]->piGameData[((self->ChrGameData[(var13 + 3)]->piGameDataPos[42] + ((TCBManajer__commandButtonTmp2[0] * 2) * self->ChrGameData[(var13 + 3)]->piGameDataXSize[42])) + 2)]))));
                                        if (((var28 != 0) && ((var23 * 100) <= TCBManajer_Synchro[var13]))) {
                                            {
                                            if (((TCBManajer__commandButtonTmp2[2] <= 0) && (((TCBManajer_tcbPlayer[var14]->md == 876) || (TCBManajer_tcbPlayer[var14]->md == 877)) || (TCBManajer_tcbPlayer[var14]->md == 908)))) {
                                                {
                                                for ((var2 = 0); (var2 < TCBManajer_tcbPlayer[var13]->obj->iHitNum); (++var2)) {
                                                    {
                                                    if ((TCBManajer_tcbPlayer[var13]->obj->hit[((var2 * 5) + 0)] == 2)) {
                                                        {
                                                        (TCBManajer__commandButtonTmp2[2] = 6);
                                                        break;
                                                        }
                                                    }
                                                    }
                                                }
                                                }
                                            }
                                            (var25 = var26);
                                            (var20 = var24);
                                            if ((TCBManajer__commandButtonTmp2[2] > 0)) {
                                                {
                                                (var17 = TCBManajer__commandButtonTmp2);
                                                (var10002 = (var17[2]--));
                                                (var27 = 0);
                                                while (true) {
                                                    {
                                                    (var25 = var26);
                                                    (var20 = var24);
                                                    if ((var27 >= 2)) {
                                                        {
                                                        break;
                                                        }
                                                    }
                                                    if ((((((TCBManajer_TouchesXPosGame[var27] > (var8 - 88)) && (TCBManajer_TouchesXPosGame[var27] < (var8 + 88))) && (TCBManajer_TouchesYPosGame[var27] > (var15 - 88))) && (TCBManajer_TouchesYPosGame[var27] < (var15 + 88))) && (TCBManajer_TouchesStatus[var27] != 0))) {
                                                        {
                                                        (var20 = 1);
                                                        (var25 = var28);
                                                        (var17 = TCBManajer__commandButtonTmp2);
                                                        (var10002 = (var17[0]++));
                                                        (var17 = TCBManajer__commandButtonTmp2);
                                                        (var10002 = (var17[1]--));
                                                        (TCBManajer__commandButtonTmp2[2] = 0);
                                                        break;
                                                        }
                                                    }
                                                    (++var27);
                                                    }
                                                }
                                                }
                                            }
                                            }
                                        } else {
                                            {
                                            (TCBManajer__commandButtonTmp2[1] = 0);
                                            (var25 = var26);
                                            (var20 = var24);
                                            }
                                        }
                                        }
                                    }
                                    }
                                }
                                }
                            }
                            (var32 = var20);
                            if ((!TCBManajer_AICtrl[var13])) {
                                {
                                (var32 = var20);
                                if ((TCBManajer_PlayerAttack[var13] == 0)) {
                                    {
                                    (var32 = var20);
                                    if ((TCBManajer_Synchro[var13] < TCBManajer_SynchroMax[var13])) {
                                        {
                                        (var32 = var20);
                                        if ((var20 == 0)) {
                                            {
                                            (var4 = 0);
                                            while (true) {
                                                {
                                                (var32 = var20);
                                                if ((var4 >= 5)) {
                                                    {
                                                    break;
                                                    }
                                                }
                                                if ((((((((TCBManajer_TouchesStatus[var4] == 0) && (TCBManajer_TouchesXPosGame[var4] != 0)) && (TCBManajer_TouchesXPosGame[var4] > (var36 - 32))) && (TCBManajer_TouchesXPosGame[var4] < (var36 + 32))) && (TCBManajer_TouchesYPosGame[var4] > (var35 - 32))) && (TCBManajer_TouchesYPosGame[var4] < (var35 + 64))) && (TCBManajer_PlayerAttack[var13] == 0))) {
                                                    {
                                                    (var32 = 2);
                                                    break;
                                                    }
                                                }
                                                (++var4);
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
                            (var6 = var25);
                            (var20 = var32);
                            (var7 = var10);
                            (var8 = var9);
                            if (TCBManajer_AICtrl[var13]) {
                                {
                                break;
                                }
                            }
                            (var6 = var25);
                            (var20 = var32);
                            (var7 = var10);
                            (var8 = var9);
                            if ((TCBManajer_PlayerAttack[var13] != 0)) {
                                {
                                break;
                                }
                            }
                            if ((TCBManajer_tcbPlayer[var13]->md >= 923)) {
                                {
                                (var6 = var25);
                                (var20 = var32);
                                (var7 = var10);
                                (var8 = var9);
                                if ((TCBManajer_tcbPlayer[var13]->md <= 928)) {
                                    {
                                    break;
                                    }
                                }
                                }
                            }
                            (var6 = var25);
                            (var20 = var32);
                            (var7 = var10);
                            (var8 = var9);
                            if ((var32 != 0)) {
                                {
                                break;
                                }
                            }
                            bool var33 = false;
                            (var4 = 0);
                            bool var37;
                            while (true) {
                                {
                                (var37 = var33);
                                if ((var4 >= 3)) {
                                    {
                                    break;
                                    }
                                }
                                if (((((((TCBManajer__commandButtonBuf[var13][var4] == 95) || (TCBManajer__commandButtonBuf[var13][var4] == 135)) || (TCBManajer__commandButtonBuf[var13][var4] == 175)) || (TCBManajer__commandButtonWork[var13][var4] == 95)) || (TCBManajer__commandButtonWork[var13][var4] == 135)) || (TCBManajer__commandButtonWork[var13][var4] == 175))) {
                                    {
                                    (var37 = true);
                                    break;
                                    }
                                }
                                (++var4);
                                }
                            }
                            bool var29;
                            {
                            if ((((((TCBManajer__commandButton[var13] != 95) && (TCBManajer__commandButton[var13] != 135)) && (TCBManajer__commandButton[var13] != 175)) && (TCBManajer__commandButtonWork[var13][TCBManajer_iJoyBufCount] != 95)) && (TCBManajer__commandButtonWork[var13][TCBManajer_iJoyBufCount] != 135))) {
                                {
                                (var29 = var37);
                                if ((TCBManajer__commandButtonWork[var13][TCBManajer_iJoyBufCount] != 175)) {
                                    {
                                    goto J2C_BRK_5;
                                    }
                                }
                                }
                            }
                            (var29 = true);
                            }
                            J2C_BRK_5:;
                            (var6 = var25);
                            (var20 = var32);
                            (var7 = var10);
                            (var8 = var9);
                            if (var29) {
                                {
                                break;
                                }
                            }
                            if ((TCBManajer_TapType[0] == 0)) {
                                {
                                if (TCBManajer_PlayerAir[var13]) {
                                    {
                                    (var4 = TCBManajer_getAngleKey(self, var1, TCBManajer_TapXPos[0], TCBManajer_TapYPos[0], (TCBManajer_tcbPlayer[var13]->obj->x >> 16), (TCBManajer_tcbPlayer[var13]->obj->y >> 16)));
                                    if (((var4 & 1) != 0)) {
                                        {
                                        (var20 = 8);
                                        (var6 = var25);
                                        (var7 = var10);
                                        (var8 = var9);
                                        }
                                    } else if (((var4 & 4) != 0)) {
                                        {
                                        (var20 = 9);
                                        (var6 = var25);
                                        (var7 = var10);
                                        (var8 = var9);
                                        }
                                    } else if (((var4 & 8) != 0)) {
                                        {
                                        (var20 = 10);
                                        (var6 = var25);
                                        (var7 = var10);
                                        (var8 = var9);
                                        }
                                    } else {
                                        {
                                        (var6 = var25);
                                        (var20 = var32);
                                        (var7 = var10);
                                        (var8 = var9);
                                        if (((var4 & 2) != 0)) {
                                            {
                                            (var20 = 11);
                                            (var6 = var25);
                                            (var7 = var10);
                                            (var8 = var9);
                                            }
                                        }
                                        }
                                    }
                                    break;
                                    }
                                }
                                (var4 = TCBManajer_getAngleKey(self, var1, TCBManajer_TapXPos[0], TCBManajer_TapYPos[0], (TCBManajer_tcbPlayer[var13]->obj->x >> 16), (TCBManajer_tcbPlayer[var13]->obj->y >> 16)));
                                if ((((var4 & 1) != 0) && ((var4 & 4) != 0))) {
                                    {
                                    (var20 = 12);
                                    (var6 = var25);
                                    (var7 = var10);
                                    (var8 = var9);
                                    break;
                                    }
                                }
                                if ((((var4 & 1) != 0) && ((var4 & 8) != 0))) {
                                    {
                                    (var20 = 13);
                                    (var6 = var25);
                                    (var7 = var10);
                                    (var8 = var9);
                                    break;
                                    }
                                }
                                if (((var4 & 1) != 0)) {
                                    {
                                    (var20 = 14);
                                    (var6 = var25);
                                    (var7 = var10);
                                    (var8 = var9);
                                    }
                                } else if (((var4 & 4) != 0)) {
                                    {
                                    (var20 = 15);
                                    (var6 = var25);
                                    (var7 = var10);
                                    (var8 = var9);
                                    }
                                } else {
                                    {
                                    (var6 = var25);
                                    (var20 = var32);
                                    (var7 = var10);
                                    (var8 = var9);
                                    if (((var4 & 8) != 0)) {
                                        {
                                        (var20 = 16);
                                        (var6 = var25);
                                        (var7 = var10);
                                        (var8 = var9);
                                        }
                                    }
                                    }
                                }
                                break;
                                }
                            }
                            (var6 = var25);
                            (var20 = var32);
                            (var7 = var10);
                            (var8 = var9);
                            if ((TCBManajer_TapType[0] == 1)) {
                                {
                                (var20 = 17);
                                (var7 = (TCBManajer_PlayerXPos[var13] + ((TCBManajer_TapXPos[0] - var36) << 16)));
                                (var8 = (TCBManajer_PlayerYPos[var13] + ((TCBManajer_TapYPos[0] - var35) << 16)));
                                (var6 = var25);
                                }
                            }
                            break;
                            }
                        }
                        if ((self->padID[(var4 + 1)] == (-1))) {
                            {
                            (var3 = var2);
                            }
                        } else {
                            {
                            int8_t var21 = (-1);
                            (var17[1] = Controller_GetKey(self->controller, self->padID[(var4 + 1)], 1));
                            (var17[2] = Controller_GetKey(self->controller, self->padID[(var4 + 1)], 2));
                            int32_t var16 = Controller_GetX(self->controller, self->padID[(var4 + 1)]);
                            (var15 = Controller_GetY(self->controller, self->padID[(var4 + 1)]));
                            (var7 = (var2 + 1));
                            if ((((var4 == 4) && (TCBManajer_tcbNow->_work[10] != TCBManajer_Synchro[TCBManajer_iPlayerNo])) && (TCBManajer_Synchro[TCBManajer_iPlayerNo] < 100))) {
                                {
                                }
                            }
                            if ((var17[2] != 0)) {
                                {
                                (var23 = var21);
                                if ((TCBManajer_iGamePadWork[self->padID[(var4 + 1)]] == 0)) {
                                    {
                                    (TCBManajer_iGamePadWork[self->padID[(var4 + 1)]] = 1);
                                    (var23 = var21);
                                    switch (var4) {
                                    case 0:
                                        TCBManajer__TKilx(self, var1, var7, var7);
                                        (var23 = 210);
                                        break;
                                    case 1:
                                        TCBManajer__TKilx(self, var1, var7, var7);
                                        (var23 = 331);
                                        break;
                                    case 2:
                                        TCBManajer__TKilx(self, var1, var7, var7);
                                        (var23 = 334);
                                        break;
                                    case 3:
                                        TCBManajer__TKilx(self, var1, var7, var7);
                                        (var23 = 337);
                                        break;
                                    case 4:
                                        TCBManajer__TKilx(self, var1, var7, var7);
                                        (var23 = var21);
                                        if ((TCBManajer_Synchro[TCBManajer_iPlayerNo] >= 100)) {
                                            {
                                            (var23 = 340);
                                            }
                                        }
                                    case 5:
                                        break;
                                    case 6:
                                        (TCBManajer_bPause = true);
                                        (var23 = var21);
                                        break;
                                    default:
                                        (var23 = var21);
                                    }
                                    }
                                }
                                }
                            } else {
                                {
                                {
                                if (((TCBManajer_iGamePadWork[self->padID[(var4 + 1)]] != 1) && (TCBManajer_iGamePadWork[self->padID[(var4 + 1)]] != (-1)))) {
                                    {
                                    (var23 = var21);
                                    if ((var4 != 4)) {
                                        {
                                        goto J2C_BRK_6;
                                        }
                                    }
                                    (var23 = var21);
                                    if ((TCBManajer_tcbNow->_work[10] == TCBManajer_Synchro[TCBManajer_iPlayerNo])) {
                                        {
                                        goto J2C_BRK_6;
                                        }
                                    }
                                    }
                                }
                                switch (var4) {
                                case 0:
                                    TCBManajer__TKilx(self, var1, var7, var7);
                                    (var23 = 209);
                                    break;
                                case 1:
                                    TCBManajer__TKilx(self, var1, var7, var7);
                                    (var23 = 330);
                                    break;
                                case 2:
                                    TCBManajer__TKilx(self, var1, var7, var7);
                                    (var23 = 333);
                                    break;
                                case 3:
                                    TCBManajer__TKilx(self, var1, var7, var7);
                                    (var23 = 336);
                                    break;
                                case 4:
                                    TCBManajer__TKilx(self, var1, var7, var7);
                                    (var23 = var21);
                                    if ((TCBManajer_Synchro[TCBManajer_iPlayerNo] >= 100)) {
                                        {
                                        (var23 = 339);
                                        }
                                    }
                                    break;
                                default:
                                    (var23 = var21);
                                }
                                }
                                J2C_BRK_6:;
                                int16_t var22 = var23;
                                if ((var4 == 4)) {
                                    {
                                    (var22 = var23);
                                    if ((TCBManajer_tcbNow->_work[10] < 100)) {
                                        {
                                        (var22 = var23);
                                        if ((TCBManajer_Synchro[TCBManajer_iPlayerNo] >= 100)) {
                                            {
                                            TCBManajer__TKilx(self, var1, var7, var7);
                                            (var22 = 339);
                                            }
                                        }
                                        }
                                    }
                                    }
                                }
                                (TCBManajer_iGamePadWork[self->padID[(var4 + 1)]] = 0);
                                (var23 = var22);
                                }
                            }
                            (var3 = var7);
                            if ((var23 >= 0)) {
                                {
                                if (((!Utility_HideGamepad()) && (!TCBManajer_gamepadInputActive))) {
                                    TCBManajer_CreatePanelSingle(self, var1, var7, 5, var23, var8, 0, var16, var15);
                                }
                                (var3 = var7);
                                }
                            }
                            }
                        }
                        (++var4);
                        (var2 = var3);
                        }
                    }
                    }
                } else {
                    {
                    TCBManajer__TKilx(self, var1, var3, (var3 + 6));
                    (TCBManajer_iGamePadWork[0] = (-1));
                    (TCBManajer_iGamePadWork[1] = (-1));
                    (TCBManajer_iGamePadWork[2] = (-1));
                    (TCBManajer_iGamePadWork[3] = (-1));
                    (TCBManajer_iGamePadWork[4] = (-1));
                    (TCBManajer_iGamePadWork[5] = (-1));
                    (TCBManajer_iGamePadWork[6] = (-1));
                    (TCBManajer_iGamePadWork[7] = (-1));
                    (var8 = var9);
                    (var7 = var10);
                    (var20 = var12);
                    }
                }
                if ((TCBManajer_bBTSend || TCBManajer_bBTRevOK)) {
                    {
                    if ((TCBManajer_iJoyBufCount < 3)) {
                        {
                        (TCBManajer_CPURandBuf[0][TCBManajer_iJoyBufCount] = ((int32_t)((TCBManajer_genrand_int32(self, var1) % 1000LL))));
                        (TCBManajer_CPURand[0] = TCBManajer_CPURandWork[0][TCBManajer_iJoyBufCount]);
                        (TCBManajer_CPURand[1] = TCBManajer_CPURand[0]);
                        (TCBManajer_TapXBTBuf[var13][TCBManajer_iJoyBufCount] = TCBManajer_TouchesXPosGame[0]);
                        (TCBManajer_TapYBTBuf[var13][TCBManajer_iJoyBufCount] = TCBManajer_TouchesYPosGame[0]);
                        (TCBManajer_TapXBT[var13] = TCBManajer_TapXBTWork[var13][TCBManajer_iJoyBufCount]);
                        (TCBManajer_TapYBT[var13] = TCBManajer_TapYBTWork[var13][TCBManajer_iJoyBufCount]);
                        (TCBManajer_TapXBTWork[var13][TCBManajer_iJoyBufCount] = 0);
                        (TCBManajer_TapYBTWork[var13][TCBManajer_iJoyBufCount] = 0);
                        if ((TCBManajer_iPlayMode == 8)) {
                            {
                            (TCBManajer_TapXBT[var14] = TCBManajer_TapXBTWork[var14][TCBManajer_iJoyBufCount]);
                            (TCBManajer_TapYBT[var14] = TCBManajer_TapYBTWork[var14][TCBManajer_iJoyBufCount]);
                            (TCBManajer_TapXBTWork[var14][TCBManajer_iJoyBufCount] = 0);
                            (TCBManajer_TapYBTWork[var14][TCBManajer_iJoyBufCount] = 0);
                            }
                        }
                        (TCBManajer_JoyTrigBuf[var13][TCBManajer_iJoyBufCount] = 0);
                        (TCBManajer_JoyBuf[var13][TCBManajer_iJoyBufCount] = 0);
                        if ((TCBManajer_iMarkVisible == 0)) {
                            {
                            (TCBManajer_JoyTrigBuf[var13][TCBManajer_iJoyBufCount] = TCBManajer_GetGamePadKey(self, var1, 0));
                            (TCBManajer_JoyBuf[var13][TCBManajer_iJoyBufCount] = TCBManajer_GetGamePadKey(self, var1, 2));
                            if ((!TCBManajer_AngryOn[var13])) {
                                {
                                if ((TCBManajer_Angry[var13] < 100)) {
                                    {
                                    (var17 = TCBManajer_JoyTrigBuf[var13]);
                                    (var3 = TCBManajer_iJoyBufCount);
                                    (var17[var3] &= (-553648129));
                                    (var17 = TCBManajer_JoyBuf[var13]);
                                    (var3 = TCBManajer_iJoyBufCount);
                                    (var17[var3] &= (-553648129));
                                    }
                                } else if ((((TCBManajer_JoyTrigBuf[var13][TCBManajer_iJoyBufCount] & 553648128) != 0) && (TCBManajer_PlayerAttack[var13] != 0))) {
                                    {
                                    (var17 = TCBManajer_JoyTrigBuf[var13]);
                                    (var3 = TCBManajer_iJoyBufCount);
                                    (var17[var3] &= (-553648129));
                                    (var17 = TCBManajer_JoyBuf[var13]);
                                    (var3 = TCBManajer_iJoyBufCount);
                                    (var17[var3] &= (-553648129));
                                    }
                                }
                                }
                            } else if ((TCBManajer_Synchro[var13] < 200)) {
                                {
                                (var17 = TCBManajer_JoyTrigBuf[var13]);
                                (var3 = TCBManajer_iJoyBufCount);
                                (var17[var3] &= (-553648129));
                                (var17 = TCBManajer_JoyBuf[var13]);
                                (var3 = TCBManajer_iJoyBufCount);
                                (var17[var3] &= (-553648129));
                                }
                            }
                            }
                        }
                        (TCBManajer_JoyTrig[var13] = TCBManajer_JoyTrigWork[var13][TCBManajer_iJoyBufCount]);
                        (TCBManajer_Joy[var13] = TCBManajer_JoyWork[var13][TCBManajer_iJoyBufCount]);
                        if (((((TCBManajer_iPlayMode != 8) && (TCBManajer_isMission(self, var1) == 0)) && (TCBManajer_iMissionJoyFillter != 0)) && (TCBManajer_iStage <= 3))) {
                            {
                            (var17 = TCBManajer_JoyTrig);
                            (var17[var13] &= TCBManajer_iMissionJoyFillter);
                            (var17 = TCBManajer_Joy);
                            (var17[var13] &= TCBManajer_iMissionJoyFillter);
                            }
                        }
                        (TCBManajer_JoyTrigWork[var13][TCBManajer_iJoyBufCount] = 0);
                        (TCBManajer_JoyWork[var13][TCBManajer_iJoyBufCount] = 0);
                        if ((TCBManajer_iPlayMode == 8)) {
                            {
                            if ((TCBManajer_iBTJoyCount <= 0)) {
                                {
                                (TCBManajer_JoyTrig[var14] = TCBManajer_JoyTrigWork[var14][TCBManajer_iJoyBufCount]);
                                (TCBManajer_Joy[var14] = TCBManajer_JoyWork[var14][TCBManajer_iJoyBufCount]);
                                }
                            } else {
                                {
                                (TCBManajer_JoyTrig[var14] = 0);
                                (TCBManajer_Joy[var14] = 0);
                                (TCBManajer_JoyTrig[var13] = 0);
                                (TCBManajer_Joy[var13] = 0);
                                }
                            }
                            (TCBManajer_JoyTrigWork[var14][TCBManajer_iJoyBufCount] = 0);
                            (TCBManajer_JoyWork[var14][TCBManajer_iJoyBufCount] = 0);
                            }
                        }
                        (TCBManajer_TouchesCommandBuf[var13][TCBManajer_iJoyBufCount] = var20);
                        (TCBManajer__commandButtonBuf[var13][TCBManajer_iJoyBufCount] = var6);
                        (TCBManajer_TouchesVal1Buf[var13][TCBManajer_iJoyBufCount] = var7);
                        (TCBManajer_TouchesVal2Buf[var13][TCBManajer_iJoyBufCount] = var8);
                        (TCBManajer_TouchesCommand[var13] = TCBManajer_TouchesCommandWork[var13][TCBManajer_iJoyBufCount]);
                        (TCBManajer__commandButton[var13] = TCBManajer__commandButtonWork[var13][TCBManajer_iJoyBufCount]);
                        (TCBManajer_TouchesVal1[var13] = TCBManajer_TouchesVal1Work[var13][TCBManajer_iJoyBufCount]);
                        (TCBManajer_TouchesVal2[var13] = TCBManajer_TouchesVal2Work[var13][TCBManajer_iJoyBufCount]);
                        (TCBManajer_TouchesCommandWork[var13][TCBManajer_iJoyBufCount] = 0);
                        (TCBManajer__commandButtonWork[var13][TCBManajer_iJoyBufCount] = 0);
                        (TCBManajer_TouchesVal1Work[var13][TCBManajer_iJoyBufCount] = 0);
                        (TCBManajer_TouchesVal2Work[var13][TCBManajer_iJoyBufCount] = 0);
                        if ((TCBManajer_iPlayMode == 8)) {
                            {
                            if ((TCBManajer_iBTJoyCount <= 0)) {
                                {
                                (TCBManajer_TouchesCommand[var14] = TCBManajer_TouchesCommandWork[var14][TCBManajer_iJoyBufCount]);
                                (TCBManajer__commandButton[var14] = TCBManajer__commandButtonWork[var14][TCBManajer_iJoyBufCount]);
                                (TCBManajer_TouchesVal1[var14] = TCBManajer_TouchesVal1Work[var14][TCBManajer_iJoyBufCount]);
                                (TCBManajer_TouchesVal2[var14] = TCBManajer_TouchesVal2Work[var14][TCBManajer_iJoyBufCount]);
                                }
                            } else {
                                {
                                (TCBManajer_TouchesCommand[var14] = 0);
                                (TCBManajer__commandButton[var14] = 0);
                                (TCBManajer_TouchesVal1[var14] = 0);
                                (TCBManajer_TouchesVal2[var14] = 0);
                                (TCBManajer_TouchesCommand[var13] = 0);
                                (TCBManajer__commandButton[var13] = 0);
                                (TCBManajer_TouchesVal1[var13] = 0);
                                (TCBManajer_TouchesVal2[var13] = 0);
                                }
                            }
                            (TCBManajer_TouchesCommandWork[var14][TCBManajer_iJoyBufCount] = 0);
                            (TCBManajer__commandButtonWork[var14][TCBManajer_iJoyBufCount] = 0);
                            (TCBManajer_TouchesVal1Work[var14][TCBManajer_iJoyBufCount] = 0);
                            (TCBManajer_TouchesVal2Work[var14][TCBManajer_iJoyBufCount] = 0);
                            }
                        }
                        (--TCBManajer_iBTJoyCount);
                        }
                    }
                    (++TCBManajer_iJoyBufCount);
                    }
                }
                if ((((!TCBManajer_bBTSend) && (!TCBManajer_bBTDataSetOK)) || TCBManajer_bBTSendGo)) {
                    {
                    (TCBManajer_bBTSendGo = false);
                    TCBManajer_BTDataSet(self, var1, 3);
                    (TCBManajer_iJoyBufCount = 0);
                    }
                }
                (TCBManajer_tcbNow->_work[10] = TCBManajer_Synchro[TCBManajer_iPlayerNo]);
                (TCBManajer_tcbNow->_work[11] = TCBManajer_Angry[TCBManajer_iPlayerNo]);
                }
            }
            }
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        break;
    case 39:
        TCBManajer__SetAct(self, var1, TCBManajer_tcbNow->_work[0], TCBManajer_tcbNow->_work[1]);
        TCBManajer__SetObj(self, var1, TCBManajer_tcbNow->_work[2]);
        TCBManajer_SpriteSet(self, TCBManajer_objExec, TCBManajer_tcbNow->_work[3]);
        (TCBManajer_tcbNow->_work[10] = 0);
        (TCBManajer_tcbNow->md = 40);
        (TCBManajer_tcbNow->lp = 0);
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 40:
        (TCBManajer_objExec->img = 0);
        (TCBManajer_objExec->apt = 1);
        (TCBManajer_objExec->x = (TCBManajer_tcbNow->_work[4] << 16));
        (TCBManajer_objExec->y = (TCBManajer_tcbNow->_work[5] << 16));
        TCBManajer_SpriteRun(self, TCBManajer_objExec);
        (TCBManajer_tcbNow->md = 41);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 41:
        if ((TCBManajer_tcbNow->_work[6] <= TCBManajer_tcbNow->_work[10])) {
            {
            (TCBManajer_tcbNow->_work[10] = 0);
            TCBManajer_SpriteRun(self, TCBManajer_objExec);
            }
        } else {
            {
            (var18 = TCBManajer_tcbNow->_work);
            (var10002 = (var18[10]++));
            }
        }
    }
}
