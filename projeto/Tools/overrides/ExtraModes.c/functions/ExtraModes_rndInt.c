static int32_t ExtraModes_rndInt(int32_t bound) {
    return bound > 0 ? (int32_t)(ExtraModes_rndRaw() % (uint32_t)bound) : 0;
}
