static bool ExtraModes_rndBool(void) {
    return (ExtraModes_rndRaw() >> 16) & 1;
}
