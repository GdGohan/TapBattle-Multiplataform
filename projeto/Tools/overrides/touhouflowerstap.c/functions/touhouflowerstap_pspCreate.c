/* PSP: a Activity Android nao existe, entao onCreate() nunca roda. Esta funcao faz a parte
 * de onCreate que o jogo precisa (tamanho de ConfigData e dos arrays por personagem) e os
 * carregamentos de arquivos de configuracao. Chamar depois de j2c_clinit_all() e de
 * Utility_activ/Utility_SetGlobalWork, antes de TCBManajer_Init. */
void touhouflowerstap_pspCreate(touhouflowerstap *self) {
    (void)self;
    (touhouflowerstap_totalchars = (touhouflowerstap_countCharFilesInAssets(Utility_activ) + touhouflowerstap_countCharFiles(Utility_activ)));
    (touhouflowerstap_configdata = ((int32_t)((((touhouflowerstap_totalchars >= 90) ? touhouflowerstap_totalchars : 90) * 143.4))));
    (TCBManajer_ConfigData = J2C_NEWARR(int8_t, touhouflowerstap_configdata));
    (TCBManajer_bCardLevelBuf = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCardNoSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCardVersionSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCharIndex = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCharNoSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    (TCBManajer_bCharVersionSv = J2C_NEWARR(int8_t, touhouflowerstap_totalchars));
    Utility_writeExtraFiles();
    Utility_loadZeni();
    Utility_loadGamepadConfig();
    (NewsData_news = NULL);
}
