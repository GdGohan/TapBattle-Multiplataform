void ExtraModes_buildTournament(int32_t * avail) {
    int32_t size = ExtraModes_cfgTournamentSize[ExtraModes_difficulty];
    int32_t rounds = 1;
    while ((((1 << rounds) < size) && (rounds < 5))) {
        (rounds++);
    }
    (ExtraModes_tRounds = rounds);
    (ExtraModes_tSize = (1 << rounds));
    J2CList * pool = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(avail); j2c_iNone++) {
        int32_t c = avail[j2c_iNone];
        if ((c != ExtraModes_playerChar)) {
            J2CList_add(pool, J2C_box(c));
        }
    }
    if ((J2CList_size(pool) == 0)) {
        J2CList_add(pool, J2C_box(ExtraModes_playerChar));
    }
    ExtraModes_shuffleList(pool);
    (ExtraModes_slots = J2C_NEWARR(int32_t, ExtraModes_tSize));
    (ExtraModes_playerSlot = ExtraModes_rndInt(ExtraModes_tSize));
    int32_t pi = 0;
    for (int32_t i = 0; (i < ExtraModes_tSize); (i++)) {
        {
        if ((i == ExtraModes_playerSlot)) {
            (ExtraModes_slots[i] = ExtraModes_playerChar);
        } else {
            (ExtraModes_slots[i] = J2C_unboxi(J2CList_get(pool, ((pi++) % J2CList_size(pool)))));
        }
        }
    }
    (ExtraModes_aiWin = J2C_NEWARR2(int32_t *, (rounds + 1), 0));
    (ExtraModes_aiWin[0] = J2C_arrcopyOf(ExtraModes_slots, (int32_t)J2C_ALEN(ExtraModes_slots), sizeof(*(ExtraModes_slots))));   /* slots.clone() (antes TODO = NULL -> crash na chave do torneio) */
    for (int32_t L = 1; (L <= rounds); (L++)) {
        {
        int32_t n = (ExtraModes_tSize >> L);
        (ExtraModes_aiWin[L] = J2C_NEWARR(int32_t, n));
        for (int32_t b = 0; (b < n); (b++)) {
            {
            int32_t a = ExtraModes_aiWin[(L - 1)][(2 * b)];
            int32_t c = ExtraModes_aiWin[(L - 1)][((2 * b) + 1)];
            bool hasPlayer = ((ExtraModes_playerSlot >> L) == b);
            (ExtraModes_aiWin[L][b] = (hasPlayer ? ExtraModes_playerChar : (ExtraModes_rndBool() ? a : c)));
            }
        }
        }
    }
    (ExtraModes_fights = rounds);
    (ExtraModes_opponents = J2C_NEWARR(int32_t, rounds));
    for (int32_t r = 0; (r < rounds); (r++)) {
        (ExtraModes_opponents[r] = ExtraModes_aiWin[r][((ExtraModes_playerSlot >> r) ^ 1)]);
    }
}
