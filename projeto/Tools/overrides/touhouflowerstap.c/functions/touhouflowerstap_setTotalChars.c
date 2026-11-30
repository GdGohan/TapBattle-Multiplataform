void touhouflowerstap_setTotalChars(void) {
    int32_t novoTotal = (touhouflowerstap_countCharFilesInAssets(Utility_activ) + touhouflowerstap_countCharFiles(Utility_activ));
    if ((touhouflowerstap_totalchars >= novoTotal)) {
        return;
    }
    (touhouflowerstap_totalchars = novoTotal);
    if ((touhouflowerstap_totalchars >= 90)) {
        {
        int32_t nc = ((int32_t)((touhouflowerstap_totalchars * 143.4)));
        (touhouflowerstap_configdata = nc);
        (TCBManajer_ConfigData = (int8_t *)J2C_arrcopyOf(TCBManajer_ConfigData, touhouflowerstap_configdata, sizeof(int8_t)));
        }
    }
    (TCBManajer_bCardLevelBuf = (int8_t *)J2C_arrcopyOf(TCBManajer_bCardLevelBuf, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCardNoSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCardNoSv, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCardVersionSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCardVersionSv, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCharIndex = (int8_t *)J2C_arrcopyOf(TCBManajer_bCharIndex, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCharNoSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCharNoSv, touhouflowerstap_totalchars, sizeof(int8_t)));
    (TCBManajer_bCharVersionSv = (int8_t *)J2C_arrcopyOf(TCBManajer_bCharVersionSv, touhouflowerstap_totalchars, sizeof(int8_t)));
}
