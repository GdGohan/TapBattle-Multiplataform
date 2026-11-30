void TCBManajer_InitCard(TCBManajer *self, GlobalWork * var1) {
    int32_t var2;
    /* gamedata.pac nao carregou (leitura falhou ou faltou memoria): sem esta guarda o proximo laco le piGameDataYSize[160] de um
     * ponteiro NULL (SIGSEGV em 0x280, o crash do PSP ao tocar em Battle). Registra o motivo e segue sem inicializar as cartas. */
    if (self->pGameData == NULL || self->pGameData->piGameDataYSize == NULL) {
        Log_e("TCB", "InitCard: gamedata nao carregado; verifique gamedata.pac e a memoria livre");
        return;
    }
    for ((var2 = 0); (var2 < 90); (++var2)) {
        {
        (TCBManajer_ConfigData[(var2 + 11000)] = 0);
        }
    }
    for ((var2 = 0); (var2 < self->pGameData->piGameDataYSize[160]); (++var2)) {
        {
        TCBManajer_AddCard(self, var1, self->pGameData->piGameData[((self->pGameData->piGameDataPos[160] + (self->pGameData->piGameDataXSize[160] * var2)) + 0)], self->pGameData->piGameData[((self->pGameData->piGameDataPos[160] + (self->pGameData->piGameDataXSize[160] * var2)) + 1)]);
        }
    }
    (TCBManajer_ConfigData[11000] = 1);
}
