void ExtraModes_buildEvent(int32_t * avail) {
    Event * e = ExtraModes_currentEvent;
    if ((e == NULL)) {
        {
        (ExtraModes_mode = ExtraModes_NONE);
        return;
        }
    }
    (ExtraModes_fights = J2C_ALEN(e->cpu));
    (ExtraModes_opponents = J2C_NEWARR(int32_t, ExtraModes_fights));
    for (int32_t i = 0; (i < ExtraModes_fights); (i++)) {
        {
        int32_t c = e->cpu[i];
<<<<<<< HEAD
        (ExtraModes_opponents[i] = ((c < 0) ? avail[ExtraModes_rndInt(J2C_ALEN(avail))] : c));
=======
        (ExtraModes_opponents[i] = (((c < 0) || (c >= touhouflowerstap_totalchars)) ? avail[ExtraModes_rndInt(J2C_ALEN(avail))] : c));
>>>>>>> deec5fe (commit)
        }
    }
    (ExtraModes_backs = e->back);
}
