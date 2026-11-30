void ExtraModes_buildMission(int32_t * avail) {
    (ExtraModes_fights = ExtraModes_cfgMissionFights);
    (ExtraModes_opponents = J2C_NEWARR(int32_t, ExtraModes_fights));
    int32_t prev = (-1);
    for (int32_t i = 0; (i < ExtraModes_fights); (i++)) {
        {
        int32_t c = avail[ExtraModes_rndInt(J2C_ALEN(avail))];
        if ((J2C_ALEN(avail) > 1)) {
            {
            int32_t guard = 0;
            while (((c == prev) && ((guard++) < 20))) {
                (c = avail[ExtraModes_rndInt(J2C_ALEN(avail))]);
            }
            }
        }
        (ExtraModes_opponents[i] = c);
        (prev = c);
        }
    }
}
