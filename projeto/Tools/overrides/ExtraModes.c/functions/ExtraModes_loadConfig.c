void ExtraModes_loadConfig(void) {
    if (ExtraModes_cfgLoaded) {
        return;
    }
    (ExtraModes_cfgLoaded = true);
    File * f = Utility_getFile("Config/Modes.ini");
    if ((!File_exists(f))) {
        {
        ExtraModes_writeText("Config/Modes.ini", J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("// Modos extras (Tournament / Mission 100 / Events)\n", "UseModes=true\n"), "// Quantidade de lutadores na chave do torneio por dificuldade (potência de 2: 2,4,8,16,32)\n"), "TournamentEasy=4\n"), "TournamentNormal=8\n"), "TournamentHard=16\n"), "// Número de lutas do Mission 100\n"), "Mission100Fights=100\n"));
        }
    }
    J2CList * j2c_lines = ExtraModes_readLines("Config/Modes.ini");
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(j2c_lines); j2c_iNone++) {
        const char * raw = (const char *)J2CList_get(j2c_lines, j2c_iNone);
        {
        const char * l = Str_trim(raw);
        if ((ExtraModes_isComment(l) || (Str_indexOfC(l, '=') < 0))) {
            continue;
        }
        const char * k = Str_trim(Str_sub2(l, 0, Str_indexOfC(l, '=')));
        const char * v = Str_trim(Str_sub(l, (Str_indexOfC(l, '=') + 1)));
        if (Str_eqIC(k, "UseModes")) {
            (ExtraModes_cfgUse = Str_eqIC(v, "true"));
        } else if (Str_eqIC(k, "TournamentEasy")) {
            (ExtraModes_cfgTournamentSize[0] = ExtraModes_toInt(v, 4));
        } else if (Str_eqIC(k, "TournamentNormal")) {
            (ExtraModes_cfgTournamentSize[1] = ExtraModes_toInt(v, 8));
        } else if (Str_eqIC(k, "TournamentHard")) {
            (ExtraModes_cfgTournamentSize[2] = ExtraModes_toInt(v, 16));
        } else if (Str_eqIC(k, "Mission100Fights")) {
            (ExtraModes_cfgMissionFights = fmax(1, fmin(999, ExtraModes_toInt(v, 100))));
        }
        }
    }
}
