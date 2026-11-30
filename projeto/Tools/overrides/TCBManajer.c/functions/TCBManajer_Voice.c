void TCBManajer_Voice(TCBManajer *self, GlobalWork * var1, int32_t var2, int32_t var3, int32_t var4) {
    /* J2C_REVIEW: try/catch aproximado */
    if ((self == NULL) || (self->ChrGameData == NULL)) {
        return;
    }
    TCBManajer_waitWhileChrLoading();
    if ((var2 == 0)) {
        {
        int32_t voiceGameDataIndex = (var3 + 3);
        if ((voiceGameDataIndex < 0) || (voiceGameDataIndex >= (int32_t)J2C_ALEN(self->ChrGameData))) {
            return;
        }
        GameData *voiceGameData = self->ChrGameData[voiceGameDataIndex];
        if ((voiceGameData == NULL) || (voiceGameData->piGameData == NULL) ||
            (voiceGameData->piGameDataPos == NULL) || (voiceGameData->piGameDataXSize == NULL) ||
            (J2C_ALEN(voiceGameData->piGameDataPos) <= 36) ||
            (J2C_ALEN(voiceGameData->piGameDataXSize) <= 36)) {
            return;
        }
        int64_t voiceDataIndex = ((int64_t)voiceGameData->piGameDataPos[36] +
                                  ((int64_t)voiceGameData->piGameDataXSize[36] * var4));
        if ((voiceDataIndex < 0) || (voiceDataIndex >= (int64_t)J2C_ALEN(voiceGameData->piGameData))) {
            return;
        }
        if ((voiceGameData->piGameData[voiceDataIndex] > 0)) {
            {
            int16_t var5 = voiceGameData->piGameData[voiceDataIndex];
            if ((((var3 == 1) && (80 <= var5)) && (var5 <= 1000))) {
                {
                if ((self->ChrSoundCount == NULL) || (J2C_ALEN(self->ChrSoundCount) <= 3)) {
                    return;
                }
                (var2 = (var5 + self->ChrSoundCount[3]));
                }
            } else {
                {
                (var2 = var5);
                if (((80 > var5) || (1000 <= var5))) {
                    {
                    (var2 = (var5 - 1));
                    }
                }
                }
            }
            (TCBManajer_iReqSENo = var2);
            TCBManajer_PushSE(self, var1, var2);
            }
        }
        }
    } else {
        {
        if ((((var3 == 1) && (80 <= var4)) && (var4 <= 1000))) {
            {
            if ((self->ChrSoundCount == NULL) || (J2C_ALEN(self->ChrSoundCount) <= 3)) {
                return;
            }
            (var2 = (var4 + self->ChrSoundCount[3]));
            }
        } else {
            {
            (var2 = var4);
            if (((80 > var4) || (1000 <= var4))) {
                {
                (var2 = (var4 - 1));
                }
            }
            }
        }
        (TCBManajer_iReqSENo = var2);
        TCBManajer_PushSE(self, var1, var2);
        }
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
