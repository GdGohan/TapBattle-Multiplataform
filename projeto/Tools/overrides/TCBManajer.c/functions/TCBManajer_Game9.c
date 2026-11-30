void TCBManajer_Game9(TCBManajer *self, GlobalWork * var1, int32_t var2) {
    int32_t * var32;
    const char * var34 = NULL;
    int32_t var3;
    int16_t var35;
    const char * var37 = NULL;
    bool var10001;
    int32_t var10002;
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
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 120:
        break;
    case 54:
        (TCBManajer_resk = TCBManajer_GetString(self, var1, 1, 0, 296));
        int8_t * var36;
        /* J2C_REVIEW: try/catch aproximado */
        (var36 = Utility_readDataRaw(var1->context, "mk.bin"));
        J2C_TODO("metodo de objeto sem tipo", "set");
        J2C_TODO("try/catch não traduzido", "Throwable");
        if (((var36 == NULL) || (TCBManajer_resk == NULL))) {
            {
            (TCBManajer_tcbNow->md = 77);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        (TCBManajer_tcbNow->md = 60);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 60:
        if (TCBManajer_pspOffline) {
            /* PSP: sem descarga/verificacao online. Os dados ja estao em assets/; faz o que o
             * caso 99 faz ao terminar a descarga (marca e salva) e vai direto ao titulo (693). */
            if ((TCBManajer_ConfigData[12533] == 0)) {
                (TCBManajer_ConfigData[12533] = 1);
                (TCBManajer_ConfigData[1] = 1);
                TCBManajer__FILESave(self, var1);
            }
            (TCBManajer_tcbNow->md = 693);
            (TCBManajer_tcbNow->lp = 0);
            break;
        }
        if ((TCBManajer_ConfigData[12533] == 0)) {
            {
            (TCBManajer_tcbNow->md = 61);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 82);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        (var34 = TCBManajer_GetString(self, var1, 0, 7, 29));
        if ((var34 == NULL)) {
            {
            (TCBManajer_tcbNow->md = 77);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_resk = J2C_strkeep(J2C_concat(TCBManajer_resk, var34)));
            }
        }
        break;
    case 61:
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 24596, 0, 274, 16387, 0, 0, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 256, 24597, 16469, 102, 112, 16);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 11, 24597, 16469, 98, 236, 16);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 12, 24597, 16469, 340, 236, 16);
        (TCBManajer_tcbNow->_work[14] = (-1));
        (TCBManajer_tcbNow->md = 62);
        (TCBManajer_tcbNow->lp = 0);
        TCBManajer_Game(self, var1, TCBManajer_tcbNow->md);
        break;
    case 62:
        if (TCBManajer_CheckBack(self, var1, 10000, 10000, TCBManajer_TouchesStatus[0])) {
            {
            (TCBManajer_tcbNow->_work[14] = 0);
            (TCBManajer_iReqSENo = 0);
            TCBManajer_PushSE(self, var1, 0);
            (TCBManajer_tcbNow->md = 63);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (var35 = 306);
            for ((var2 = 0); (var2 < 2); (++var2)) {
                {
                if ((((((TCBManajer_TouchesXPos[0] > var35) && (TCBManajer_TouchesXPos[0] < (var35 + 120))) && (TCBManajer_TouchesYPos[0] > 220)) && (TCBManajer_TouchesYPos[0] < (220 + 50))) && (TCBManajer_TouchesStatus[0] != 0))) {
                    {
                    (TCBManajer_iReqSENo = 0);
                    TCBManajer_PushSE(self, var1, 0);
                    (TCBManajer_tcbNow->_work[14] = var2);
                    (TCBManajer_tcbNow->md = 63);
                    (TCBManajer_tcbNow->lp = 0);
                    break;
                    }
                }
                (var35 = 60);
                }
            }
            }
        }
        if ((TCBManajer_tcbNow->_work[14] >= 0)) {
            {
            TCBManajer__TKilx(self, var1, 24596, 24596);
            TCBManajer_CreatePanelSingle(self, var1, 24596, 0, (TCBManajer_tcbNow->_work[14] + 255), 16387, 0, 0, 0);
            }
        }
        break;
    case 63:
        TCBManajer__TLoop(self, var1, 45, 64);
        break;
    case 64:
        if ((TCBManajer_tcbNow->_work[14] == 0)) {
            {
            TCBManajer__TKilx(self, var1, 8193, 65535);
            (TCBManajer_tcbNow->md = 65);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 82);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 65:
        TCBManajer__TLoop(self, var1, 3, 66);
        break;
    case 66:
        TCBManajer__TKilx(self, var1, 4096, 65535);
        (var1->bThreadActive = false);
        break;
    case 67:
        if ((TCBManajer_TouchesStatus[0] != 0)) {
            {
            (TCBManajer_tcbNow->md = 685);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 68:
        {
        /* J2C_REVIEW: try/catch aproximado */
        int8_t * var39 = Utility_http2data("http://sd01.fas.ne.jp/~mig27.vis.ne.jp/dragonballtap/appversion.php");
        (var34 = J2C_sjisToUtf8(var39, 0, 0x7FFFFFFF));
        if (Str_eq(var34, "1")) {
            {
            (TCBManajer_tcbNow->md = 82);
            (TCBManajer_tcbNow->lp = 0);
            break;
            }
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        /* J2C_REVIEW: try/catch aproximado */
        (TCBManajer_tcbNow->md = 69);
        (TCBManajer_tcbNow->lp = 0);
        break;
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
        J2C_BRK_1:;
        (TCBManajer_tcbNow->md = 71);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 69:
        TCBManajer__TKilx(self, var1, 24576, 24676);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 24596, 0, 296, 16387, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 250, 24576, 16394, 0, 130, 16);
        (TCBManajer_tcbNow->md = 70);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 70:
        if ((TCBManajer_TouchesStatus[0] != 0)) {
            {
            (var1->bThreadActive = false);
            }
        }
        break;
    case 71:
        TCBManajer__TKilx(self, var1, 28672, 28772);
        TCBManajer_ClearCharDLALL(self, var1);
        TCBManajer__TKilx(self, var1, 24576, 24676);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 24596, 0, 296, 16387, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 251, 24576, 16394, 120, 130, 16);
        (TCBManajer_tcbNow->md = 72);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 72:
        if ((TCBManajer_TouchesStatus[0] != 0)) {
            {
            (TCBManajer_tcbNow->md = 73);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 73:
        TCBManajer__TKilx(self, var1, 28672, 28772);
        TCBManajer__TKilx(self, var1, 24576, 24676);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 24596, 0, 274, 16387, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 314, 24597, 16469, 72, 112, 16);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 11, 24597, 16469, 98, 236, 16);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 12, 24597, 16469, 340, 236, 16);
        (TCBManajer_tcbNow->_work[14] = (-1));
        (TCBManajer_tcbNow->md = 74);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 74:
        if (TCBManajer_CheckBack(self, var1, 10000, 10000, TCBManajer_TouchesStatus[0])) {
            {
            (TCBManajer_tcbNow->_work[14] = 0);
            (TCBManajer_iReqSENo = 0);
            TCBManajer_PushSE(self, var1, 0);
            (TCBManajer_tcbNow->md = 75);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (var35 = 306);
            for ((var2 = 0); (var2 < 2); (++var2)) {
                {
                if ((((((TCBManajer_TouchesXPos[0] > var35) && (TCBManajer_TouchesXPos[0] < (var35 + 120))) && (TCBManajer_TouchesYPos[0] > 220)) && (TCBManajer_TouchesYPos[0] < (220 + 50))) && (TCBManajer_TouchesStatus[0] != 0))) {
                    {
                    (TCBManajer_iReqSENo = 0);
                    TCBManajer_PushSE(self, var1, 0);
                    (TCBManajer_tcbNow->_work[14] = var2);
                    (TCBManajer_tcbNow->md = 75);
                    (TCBManajer_tcbNow->lp = 0);
                    break;
                    }
                }
                (var35 = 60);
                }
            }
            }
        }
        if ((TCBManajer_tcbNow->_work[14] >= 0)) {
            {
            TCBManajer__TKilx(self, var1, 24596, 24596);
            TCBManajer_CreatePanelSingle(self, var1, 24596, 0, (TCBManajer_tcbNow->_work[14] + 255), 16387, 0, 0, 0);
            }
        }
        break;
    case 75:
        TCBManajer__TLoop(self, var1, 45, 76);
        break;
    case 76:
        if ((TCBManajer_tcbNow->_work[14] == 0)) {
            {
            TCBManajer__TKilx(self, var1, 8192, 65535);
            (var1->bThreadActive = false);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 82);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 77:
        TCBManajer__TKilx(self, var1, 28672, 28772);
        TCBManajer_ClearCharDLALL(self, var1);
        TCBManajer__TKilx(self, var1, 24576, 24676);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 24596, 0, 296, 16387, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 250, 24576, 16394, 130, 160, 16);
        (TCBManajer_tcbNow->md = 78);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 78:
        if ((TCBManajer_TouchesStatus[0] != 0)) {
            {
            TCBManajer__TKilx(self, var1, 8192, 65535);
            (var1->bThreadActive = false);
            }
        }
        break;
    case 79:
        TCBManajer__TKilx(self, var1, 28672, 28772);
        TCBManajer__TKilx(self, var1, 24576, 24676);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 24596, 0, 296, 16387, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 255, 24576, 16394, 100, 160, 16);
        (TCBManajer_tcbNow->md = 72);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 80:
        TCBManajer__TKilx(self, var1, 28672, 28772);
        TCBManajer__TKilx(self, var1, 24576, 24676);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 24596, 0, 296, 16387, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 252, 24576, 16394, 100, 160, 16);
        (TCBManajer_tcbNow->md = 81);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 81:
        if ((TCBManajer_TouchesStatus[0] != 0)) {
            {
            (TCBManajer_tcbNow->md = 693);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 82:
        TCBManajer_DL_SetAPI(self, var1, 0);
        (TCBManajer_tcbNow->md = 83);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 83:
        (var37 = TCBManajer_GetString(self, var1, 1, 0, 297));
        if ((var37 == NULL)) {
            {
            (TCBManajer_tcbNow->md = 77);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_resk = J2C_strkeep(J2C_concat(TCBManajer_resk, var37)));
            (var34 = TCBManajer_GetString(self, var1, 0, 7, 27));
            if ((var34 == NULL)) {
                {
                (TCBManajer_tcbNow->md = 77);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                J2C_TODO("metodo de objeto sem tipo", "set");
                (TCBManajer_tcbNow->md = 84);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 84:
        TCBManajer__TKilx(self, var1, 24576, 24676);
        (TCBManajer_tcbNow->_work[9] = 0);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 253, 24576, 16385, 138, 100, 16);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 293, 16384, 0, 0, 0);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 5, 11, 16389, 0, 240, 160);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 5, 13, 16394, 0, 136, 216);
        (TCBManajer_tcbNow->md = 85);
        (TCBManajer_tcbNow->lp = 0);
        TCBManajer__TKilx(self, var1, 28672, 28772);
        (TCBManajer_LoadingDataMax = 1);
        (TCBManajer_LoadingDataPos = 0);
        TCBManajer__TaskMake(self, var1, 102, 28672);
        break;
    case 85:
        (TCBManajer_tcbNow->md = 86);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 86:
        if ((!TCBManajer_SmapDataInit(self, var1))) {
            {
            if ((TCBManajer_ConfigData[1] == 0)) {
                {
                (TCBManajer_tcbNow->md = 71);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                (TCBManajer_tcbNow->md = 80);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 87);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 87:
        if (TCBManajer_SmapDataEnd(self, var1)) {
            {
            (TCBManajer_LoadingDataPos = 1);
            (TCBManajer_tcbNow->md = 88);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 88:
        if ((TCBManajer_SmapDataError(self, var1) != 0)) {
            {
            if ((TCBManajer_ConfigData[1] == 0)) {
                {
                (TCBManajer_tcbNow->md = 71);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                (TCBManajer_tcbNow->md = 80);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        } else {
            {
            (TCBManajer_ConfigData[1] = 0);
            TCBManajer__FILESave(self, var1);
            if ((TCBManajer_SmapDataCount(self, var1, 0) <= 0)) {
                {
                if ((TCBManajer_SmapDataCount(self, var1, 1) <= 0)) {
                    {
                    TCBManajer_CreateWipeInOut(self, var1, 1);
                    (TCBManajer_tcbNow->md = 97);
                    (TCBManajer_tcbNow->lp = 0);
                    }
                } else {
                    {
                    (TCBManajer_tcbNow->md = 93);
                    (TCBManajer_tcbNow->lp = 0);
                    }
                }
                }
            } else {
                {
                TCBManajer__TKilx(self, var1, 28672, 28772);
                (TCBManajer_iCharCountSv = TCBManajer_SmapDataCount(self, var1, 0));
                (TCBManajer_LoadingDataMax = (TCBManajer_SmapDataCount(self, var1, 0) + TCBManajer_SmapDataCount(self, var1, 1)));
                (TCBManajer_LoadingDataPos = 0);
                TCBManajer__TaskMake(self, var1, 102, 28672);
                (TCBManajer_tcbNow->md = 89);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 89:
        if ((TCBManajer_tcbNow->_work[9] < TCBManajer_iCharCountSv)) {
            {
            (TCBManajer_tcbNow->_work[8] = TCBManajer_tcbNow->_work[9]);
            (TCBManajer_tcbNow->_work[10] = TCBManajer_SmapDataNo(self, var1, 0, TCBManajer_tcbNow->_work[9]));
            (var3 = TCBManajer_tcbNow->_work[10]);
            (var2 = TCBManajer_SmapDataVersion(self, var1, 0, TCBManajer_tcbNow->_work[9]));
            if (((!TCBManajer_CheckCharctorFiles(self, var1, var3)) || (TCBManajer_GetCharVersion(self, var1, var3) != var2))) {
                {
                (TCBManajer_tcbNow->md = 91);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            (++TCBManajer_LoadingDataPos);
            (var32 = TCBManajer_tcbNow->_work);
            (var10002 = (var32[9]++));
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 90);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 90:
        TCBManajer__FILESave(self, var1);
        (TCBManajer_tcbNow->md = 93);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 91:
        TCBManajer_DL_SetURL(self, var1, TCBManajer_SmapDataURL(self, var1, 0, TCBManajer_tcbNow->_work[8]));
        (TCBManajer_tcbNow->md = 92);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 92:
        (var2 = TCBManajer_tcbNow->_work[10]);
        if (((!TCBManajer_bResume) && (TCBManajer_DL_GetError(self, var1) == 0))) {
            {
            if ((!TCBManajer_DL_IsDownload(self, var1))) {
                {
                if ((TCBManajer_DL_GetData(self, var1) != NULL)) {
                    {
                    if ((!TCBManajer_pack_unpack(self, var1, TCBManajer_DL_GetData(self, var1), TCBManajer_DL_GetSize(self, var1), 0, var2))) {
                        {
                        TCBManajer_DL_ClearData(self, var1);
                        (TCBManajer_ConfigData[1] = 0);
                        TCBManajer_ClearCharDL(self, var1, var2);
                        TCBManajer__FILESave(self, var1);
                        (TCBManajer_tcbNow->md = 79);
                        (TCBManajer_tcbNow->lp = 0);
                        }
                    } else {
                        {
                        TCBManajer_SetCharVersion(self, var1, var2, TCBManajer_SmapDataVersion(self, var1, 0, TCBManajer_tcbNow->_work[8]));
                        TCBManajer_SetCharDL(self, var1, var2);
                        TCBManajer_DL_ClearData(self, var1);
                        (TCBManajer_tcbNow->md = 89);
                        (TCBManajer_tcbNow->lp = 0);
                        }
                    }
                    }
                } else {
                    {
                    TCBManajer_ClearCharDLALL(self, var1);
                    (TCBManajer_tcbNow->md = 71);
                    (TCBManajer_tcbNow->lp = 0);
                    }
                }
                }
            }
            }
        } else {
            {
            TCBManajer_DL_ClearData(self, var1);
            (TCBManajer_ConfigData[1] = 0);
            TCBManajer_ClearCharDL(self, var1, var2);
            TCBManajer__FILESave(self, var1);
            (TCBManajer_tcbNow->md = 79);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 93:
        TCBManajer__TKilx(self, var1, 24576, 24676);
        (TCBManajer_iCardCountSv = TCBManajer_SmapDataCount(self, var1, 1));
        (TCBManajer_tcbNow->_work[9] = 0);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 253, 24576, 16385, 138, 100, 16);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 5, 11, 16389, 0, 240, 160);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 5, 13, 16389, 0, 136, 216);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 293, 16384, 0, 0, 0);
        (TCBManajer_tcbNow->md = 94);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 94:
        (TCBManajer_tcbNow->md = 95);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 95:
        (TCBManajer_tcbNow->md = 96);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 96:
        if ((TCBManajer_tcbNow->_work[9] < TCBManajer_iCardCountSv)) {
            {
            (TCBManajer_tcbNow->_work[8] = TCBManajer_tcbNow->_work[9]);
            (TCBManajer_tcbNow->_work[10] = TCBManajer_SmapDataNo(self, var1, 1, TCBManajer_tcbNow->_work[9]));
            (var3 = TCBManajer_tcbNow->_work[10]);
            (var2 = TCBManajer_SmapDataVersion(self, var1, 1, TCBManajer_tcbNow->_work[9]));
            if ((TCBManajer_GetCardVersion(self, var1, ((var3 * 10) + 1)) != var2)) {
                {
                (TCBManajer_bCardVersionSv[0] = ((int8_t)(var2)));
                (TCBManajer_tcbNow->md = 100);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            (++TCBManajer_LoadingDataPos);
            (var32 = TCBManajer_tcbNow->_work);
            (var10002 = (var32[9]++));
            }
        } else {
            {
            TCBManajer_CreateWipeInOut(self, var1, 1);
            (TCBManajer_tcbNow->md = 97);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 97:
        if (((TCBManajer_iFade == 255) || (TCBManajer_iFade == 0))) {
            {
            TCBManajer__TKilx(self, var1, 8193, 65535);
            (TCBManajer_bDrawLoading = true);
            (TCBManajer_tcbNow->md = 98);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 98:
        TCBManajer__TLoop(self, var1, 10, 99);
        break;
    case 99:
        (TCBManajer_ConfigData[12533] = 1);
        (TCBManajer_ConfigData[1] = 1);
        TCBManajer__FILESave(self, var1);
        if ((TCBManajer_iNewsEnd == 0)) {
            {
            (TCBManajer_tcbNow->md = 104);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else {
            {
            (TCBManajer_tcbNow->md = 693);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 100:
        TCBManajer_DL_SetURL(self, var1, TCBManajer_SmapDataURL(self, var1, 1, TCBManajer_tcbNow->_work[8]));
        (TCBManajer_tcbNow->md = 101);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 101:
        (var2 = TCBManajer_tcbNow->_work[10]);
        if (((!TCBManajer_bResume) && (TCBManajer_DL_GetError(self, var1) == 0))) {
            {
            if ((!TCBManajer_DL_IsDownload(self, var1))) {
                {
                if ((TCBManajer_DL_GetData(self, var1) != NULL)) {
                    {
                    if ((!TCBManajer_pack_unpack(self, var1, TCBManajer_DL_GetData(self, var1), TCBManajer_DL_GetSize(self, var1), 1, TCBManajer_tcbNow->_work[8]))) {
                        {
                        TCBManajer_DL_ClearData(self, var1);
                        (TCBManajer_ConfigData[1] = 0);
                        TCBManajer__FILESave(self, var1);
                        (TCBManajer_tcbNow->md = 79);
                        (TCBManajer_tcbNow->lp = 0);
                        }
                    } else {
                        {
                        TCBManajer_DL_ClearData(self, var1);
                        (TCBManajer_tcbNow->md = 96);
                        (TCBManajer_tcbNow->lp = 0);
                        }
                    }
                    }
                } else {
                    {
                    TCBManajer_ClearCharDLALL(self, var1);
                    (TCBManajer_tcbNow->md = 71);
                    (TCBManajer_tcbNow->lp = 0);
                    }
                }
                }
            }
            }
        } else {
            {
            TCBManajer_DL_ClearData(self, var1);
            (TCBManajer_ConfigData[1] = 0);
            TCBManajer__FILESave(self, var1);
            (TCBManajer_tcbNow->md = 79);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 102:
        (TCBManajer_tcbNow->_work[10] = 0);
        (TCBManajer_tcbNow->_work[12] = 0);
        (TCBManajer_tcbNow->_work[13] = 0);
        (TCBManajer_tcbNow->md = 103);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 103:
        if ((TCBManajer_LoadingDataMax > 0)) {
            {
            if ((TCBManajer_tcbNow->_work[10] != TCBManajer_LoadingDataPos)) {
                {
                (TCBManajer_tcbNow->_work[10] = TCBManajer_LoadingDataPos);
                (TCBManajer_tcbNow->_work[11] = ((TCBManajer_LoadingDataPos * 209) / TCBManajer_LoadingDataMax));
                }
            }
            TCBManajer__TKilx(self, var1, 28682, 28682);
            TCBManajer_CreatePanel(self, var1, 28682, 4096, 0, 16404, 0, ((TCBManajer_tcbNow->_work[11] + 136) << 16), 14155776, 0, 0, 0, 0, 0, 0, ((209 - TCBManajer_tcbNow->_work[11]) << 16), 1048576);
            }
        }
        break;
    case 104:
        TCBManajer__TKilx(self, var1, 28672, 28772);
        TCBManajer__TKilx(self, var1, 24576, 24676);
        (TCBManajer_tcbNow->_work[10] = 0);
        (TCBManajer_tcbNow->_work[9] = 0);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 253, 24581, 16385, 138, 100, 16);
        TCBManajer_CreatePanelSingle(self, var1, 24581, 5, 11, 16389, 0, 240, 160);
        TCBManajer_CreatePanelSingle(self, var1, 24581, 5, 13, 16394, 0, 136, 216);
        TCBManajer_CreatePanelSingle(self, var1, 24581, 0, 293, 16384, 0, 0, 0);
        TCBManajer_DL_SetAPI(self, var1, 0);
        TCBManajer_DL_SetURL(self, var1, "http://smap-ai.channel.or.jp/dragonball_tap/device/screensize.csv");
        (TCBManajer_tcbNow->md = 105);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 105:
        if ((!TCBManajer_DL_IsDownload(self, var1))) {
            {
            if ((TCBManajer_DL_GetData(self, var1) == NULL)) {
                {
                (TCBManajer_tcbNow->md = 106);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                {
                const char * * var7;
                /* J2C_REVIEW: try/catch aproximado */
                (var37 = J2C_sjisToUtf8(TCBManajer_DL_GetData(self, var1), 0, 0x7FFFFFFF));
                (var7 = Str_split(var37, "\r\n"));
                J2C_TODO("try/catch não traduzido", "Throwable");
                (var3 = 0);
                while (true) {
                    {
                    const char * * var10;
                    /* J2C_REVIEW: try/catch aproximado */
                    if ((var3 >= J2C_ALEN(var7))) {
                        {
                        break;
                        }
                    }
                    (var10 = Str_split(var7[var3], ","));
                    J2C_TODO("try/catch não traduzido", "Throwable");
                    if ((var10 != NULL)) {
                        {
                        {
                        const char * * var38;
                        int32_t * * var8;
                        /* J2C_REVIEW: try/catch aproximado */
                        if (((J2C_ALEN(var10) < 3) || (!Str_startsWith(var10[0], var1->build_model)))) {
                            {
                            goto J2C_BRK_4;
                            }
                        }
                        (var38 = Str_split(var10[1], "-"));
                        (var8 = J2C_NEWARR2(int32_t *, J2C_ALEN(var38), 0));
                        J2C_TODO("try/catch não traduzido", "Throwable");
                        (var2 = 0);
                        int32_t var4;
                        while (true) {
                            {
                            const char * * var9;
                            /* J2C_REVIEW: try/catch aproximado */
                            if ((var2 >= J2C_ALEN(var38))) {
                                {
                                break;
                                }
                            }
                            (var9 = Str_split(var38[var2], "\\."));
                            (var8[var2] = J2C_NEWARR(int32_t, J2C_ALEN(var9)));
                            J2C_TODO("try/catch não traduzido", "Throwable");
                            (var4 = 0);
                            while (true) {
                                {
                                /* J2C_REVIEW: try/catch aproximado */
                                if ((var4 >= J2C_ALEN(var9))) {
                                    {
                                    break;
                                    }
                                }
                                (var8[var2][var4] = ((int32_t)(strtol((const char *)(var9[var4]), NULL, (int)(10)))));
                                J2C_TODO("try/catch não traduzido", "Throwable");
                                (++var4);
                                }
                            }
                            (++var2);
                            }
                        }
                        bool var5 = true;
                        (var4 = 0);
                        while (true) {
                            {
                            /* J2C_REVIEW: try/catch aproximado */
                            if ((var4 >= J2C_ALEN(var38))) {
                                {
                                break;
                                }
                            }
                            J2C_TODO("try/catch não traduzido", "Throwable");
                            bool var33;
                            switch (var4) {
                            case 0:
                                {
                                /* J2C_REVIEW: try/catch aproximado */
                                if ((var8[var4][0] > var1->build_version[0])) {
                                    {
                                    goto J2C_BRK_5;
                                    }
                                }
                                J2C_TODO("try/catch não traduzido", "Throwable");
                                (var33 = var5);
                                /* J2C_REVIEW: try/catch aproximado */
                                if ((var8[var4][0] != var1->build_version[0])) {
                                    {
                                    break;
                                    }
                                }
                                J2C_TODO("try/catch não traduzido", "Throwable");
                                (var33 = var5);
                                /* J2C_REVIEW: try/catch aproximado */
                                if ((var8[var4][1] <= var1->build_version[1])) {
                                    {
                                    break;
                                    }
                                }
                                J2C_TODO("try/catch não traduzido", "Throwable");
                                }
                                J2C_BRK_5:;
                                (var33 = false);
                                break;
                            case 1:
                                {
                                /* J2C_REVIEW: try/catch aproximado */
                                if ((var8[var4][0] < var1->build_version[0])) {
                                    {
                                    goto J2C_BRK_6;
                                    }
                                }
                                J2C_TODO("try/catch não traduzido", "Throwable");
                                (var33 = var5);
                                /* J2C_REVIEW: try/catch aproximado */
                                if ((var8[var4][0] != var1->build_version[0])) {
                                    {
                                    break;
                                    }
                                }
                                J2C_TODO("try/catch não traduzido", "Throwable");
                                (var33 = var5);
                                /* J2C_REVIEW: try/catch aproximado */
                                if ((var8[var4][1] >= var1->build_version[1])) {
                                    {
                                    break;
                                    }
                                }
                                J2C_TODO("try/catch não traduzido", "Throwable");
                                }
                                J2C_BRK_6:;
                                (var33 = false);
                                break;
                            default:
                                (var33 = var5);
                            }
                            (++var4);
                            (var5 = var33);
                            }
                        }
                        if (var5) {
                            {
                            /* J2C_REVIEW: try/catch aproximado */
                            (var1->iFrameScalHeight = ((int32_t)(strtol((const char *)(var10[2]), NULL, (int)(10)))));
                            (var1->iFrameScalWidth = ((int32_t)((((float)(var1->iScreenBaseWidth)) * (((float)(var1->iFrameScalHeight)) / ((float)(var1->iScreenBaseHeight)))))));
                            (TCBManajer_tcbNow->md = 106);
                            (TCBManajer_tcbNow->lp = 0);
                            TCBManajer_DL_ClearData(self, var1);
                            return;
                            J2C_TODO("try/catch não traduzido", "Throwable");
                            }
                        }
                        }
                        J2C_BRK_4:;
                        }
                    }
                    (++var3);
                    }
                J2C_CONT_3:;
                }
                J2C_BRK_3:;
                }
                J2C_BRK_2:;
                TCBManajer_DL_ClearData(self, var1);
                (TCBManajer_tcbNow->md = 106);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 106:
        TCBManajer__TKilx(self, var1, 24576, 24676);
        (TCBManajer_tcbNow->_work[10] = 0);
        (TCBManajer_tcbNow->_work[9] = 0);
        TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
        TCBManajer_DrawTextClear(self, var1, 0);
        TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 253, 24581, 16385, 138, 100, 16);
        TCBManajer_CreatePanelSingle(self, var1, 24581, 5, 11, 16389, 0, 240, 160);
        TCBManajer_CreatePanelSingle(self, var1, 24581, 5, 13, 16394, 0, 136, 216);
        TCBManajer_CreatePanelSingle(self, var1, 24581, 0, 293, 16384, 0, 0, 0);
        TCBManajer_DL_SetAPI(self, var1, 0);
        TCBManajer_DL_SetURL(self, var1, "http://smap-ai.channel.or.jp/dragonball_tap/news.csv");
        (TCBManajer_tcbNow->md = 107);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 107:
        if ((!TCBManajer_DL_IsDownload(self, var1))) {
            {
            if ((TCBManajer_DL_GetData(self, var1) == NULL)) {
                {
                (TCBManajer_tcbNow->md = 113);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else if ((!TCBManajer_newsData(self, var1, TCBManajer_DL_GetData(self, var1), TCBManajer_DL_GetSize(self, var1)))) {
                {
                (TCBManajer_tcbNow->md = 113);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                (TCBManajer_tcbNow->md = 108);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 108:
        if ((TCBManajer_tcbNow->_work[9] >= TCBManajer_getNewsCount(self, var1))) {
            {
            (TCBManajer_tcbNow->md = 113);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else if ((!TCBManajer_checkNewsDate(self, var1, TCBManajer_tcbNow->_work[9], TCBManajer_iLanguage))) {
            {
            (var32 = TCBManajer_tcbNow->_work);
            (var10002 = (var32[9]++));
            }
        } else {
            {
            TCBManajer__TKilx(self, var1, 24576, 24676);
            TCBManajer_CreatePanelSingle(self, var1, 24576, 0, 12, 12288, 0, 0, 0);
            TCBManajer_DrawTextClear(self, var1, 0);
            TCBManajer_TextGDTString(self, var1, 0, TCBManajer_iLanguage, 253, 24581, 16385, 138, 100, 16);
            TCBManajer_CreatePanelSingle(self, var1, 24581, 5, 11, 16389, 0, 240, 160);
            TCBManajer_CreatePanelSingle(self, var1, 24581, 5, 13, 16394, 0, 136, 216);
            TCBManajer_CreatePanelSingle(self, var1, 24581, 0, 293, 16384, 0, 0, 0);
            (TCBManajer_tcbNow->md = 109);
            (TCBManajer_tcbNow->lp = 0);
            }
        }
        break;
    case 109:
        if ((!TCBManajer_DL_IsDownload(self, var1))) {
            {
            if ((TCBManajer_DL_GetData(self, var1) == NULL)) {
                {
                (var32 = TCBManajer_tcbNow->_work);
                (var10002 = (var32[9]++));
                (TCBManajer_tcbNow->md = 108);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                {
                {
                /* J2C_REVIEW: try/catch aproximado */
                if ((self->imageTexture == NULL)) {
                    {
                    AndroidGLTexture * var6 = AndroidGLTexture_new__1();
                    (self->imageTexture = var6);
                    }
                }
                J2C_TODO("try/catch não traduzido", "Throwable");
                /* J2C_REVIEW: try/catch aproximado */
                AndroidGLTexture_Dispose(self->imageTexture, var1->gl);
                AndroidGLTexture_loadTexture__2(self->imageTexture, var1->gl, TCBManajer_DL_GetData(self, var1));
                TCBManajer_DL_ClearData(self, var1);
                if ((AndroidGLTexture_GetImage(self->imageTexture) != 0)) {
                    {
                    goto J2C_BRK_7;
                    }
                }
                (var32 = TCBManajer_tcbNow->_work);
                J2C_TODO("try/catch não traduzido", "Throwable");
                (var10002 = (var32[9]++));
                /* J2C_REVIEW: try/catch aproximado */
                (TCBManajer_tcbNow->md = 108);
                (TCBManajer_tcbNow->lp = 0);
                return;
                J2C_TODO("try/catch não traduzido", "Throwable");
                }
                J2C_BRK_8:;
                (var32 = TCBManajer_tcbNow->_work);
                (var10002 = (var32[9]++));
                (TCBManajer_tcbNow->md = 108);
                (TCBManajer_tcbNow->lp = 0);
                return;
                }
                J2C_BRK_7:;
                (self->newsURL = NewsData_getWebURL(self->newsdata[TCBManajer_tcbNow->_work[9]]));
                (TCBManajer_tcbNow->md = 110);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 110:
        TCBManajer__TKilx(self, var1, 24581, 24581);
        TCBManajer_ImageDrawSet(self, var1, 24586, 16394, 0, 0, 0, 0, 480, 320);
        (var32 = TCBManajer_tcbNow->_work);
        (var10002 = (var32[9]++));
        (TCBManajer_tcbNow->md = 111);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 111:
        TCBManajer__TLoop(self, var1, 20, 112);
        break;
    case 112:
        (TCBManajer_bDrawLoading = false);
        if (TCBManajer_CheckBack(self, var1, (-500), 0, 0)) {
            {
            (TCBManajer_tcbNow->md = 108);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else if (((((TCBManajer_TouchesXPos[0] > 400) && (TCBManajer_TouchesYPos[0] > 0)) && (TCBManajer_TouchesYPos[0] < 80)) && (TCBManajer_TouchesStatus[0] != 0))) {
            {
            (TCBManajer_tcbNow->md = 108);
            (TCBManajer_tcbNow->lp = 0);
            }
        } else if ((TCBManajer_TouchesStatus[0] != 0)) {
            {
            if (((self->newsURL != NULL) && (Str_len(self->newsURL) > 0))) {
                {
                (TCBManajer_tcbNow->md = 116);
                (TCBManajer_tcbNow->lp = 0);
                }
            } else {
                {
                (TCBManajer_tcbNow->md = 108);
                (TCBManajer_tcbNow->lp = 0);
                }
            }
            }
        }
        break;
    case 113:
        (TCBManajer_bDrawLoading = true);
        {
        /* J2C_REVIEW: try/catch aproximado */
        if ((self->imageTexture != NULL)) {
            {
            AndroidGLTexture_Dispose(self->imageTexture, var1->gl);
            }
        }
        J2C_TODO("try/catch não traduzido", "Throwable");
        /* J2C_REVIEW: try/catch aproximado */
        (self->imageTexture = NULL);
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
        J2C_BRK_9:;
        (self->newsdata = NULL);
        if ((var1->iFrameScalWidth > 0)) {
            {
            TCBManajer_CreateFramebuffer(self, var1, var1->iFrameScalWidth, var1->iFrameScalHeight);
            }
        }
        (TCBManajer_tcbNow->md = 114);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 114:
        TCBManajer__TLoop(self, var1, 30, 115);
        break;
    case 115:
        TCBManajer_DL_SetAPI(self, var1, 0);
        (TCBManajer_tcbNow->md = 693);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 116:
        (TCBManajer_bDrawLoading = true);
        TCBManajer__TLoop(self, var1, 3, 117);
        break;
    case 117:
        AndroidGLView_startBrowser(var1->glview, self->newsURL);
        (TCBManajer_tcbNow->md = 118);
        (TCBManajer_tcbNow->lp = 0);
        break;
    case 118:
        TCBManajer__TLoop(self, var1, 10, 112);
        break;
    case 119:
        TCBManajer__SetAct(self, var1, 262144, 0);
        TCBManajer__SetObj(self, var1, TCBManajer_tcbNow->_work[0]);
        (TCBManajer_objExec->x = TCBManajer_tcbNow->_work[1]);
        (TCBManajer_objExec->y = TCBManajer_tcbNow->_work[2]);
        (TCBManajer_objExec->Work[0] = TCBManajer_tcbNow->_work[3]);
        (TCBManajer_objExec->Work[1] = TCBManajer_tcbNow->_work[4]);
        (TCBManajer_objExec->Work[2] = TCBManajer_tcbNow->_work[5]);
        (TCBManajer_objExec->Work[3] = TCBManajer_tcbNow->_work[6]);
        (TCBManajer_tcbNow->md = 120);
        (TCBManajer_tcbNow->lp = 0);
    }
}
