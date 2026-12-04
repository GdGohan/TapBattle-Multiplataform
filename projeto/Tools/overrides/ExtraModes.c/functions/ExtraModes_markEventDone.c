/* Os append() do StringBuilder nao eram traduzidos: Events.sav saia vazio e a recompensa se repetia. */
void ExtraModes_markEventDone(const char * id) {
    if (ExtraModes_eventDone(id)) {
        return;
    }
    J2CSB * sb = J2CSB_new();
    J2CList * lines = ExtraModes_readLines("Config/Events.sav");
    for (int32_t i = 0; i < J2CList_size(lines); i++) {
        J2CSB_append(sb, (const char *)J2CList_get(lines, i));
        J2CSB_append(sb, "\n");
    }
    J2CSB_append(sb, "done:");
    J2CSB_append(sb, id);
    J2CSB_append(sb, "\n");
    ExtraModes_writeText("Config/Events.sav", J2CSB_str(sb));
}
