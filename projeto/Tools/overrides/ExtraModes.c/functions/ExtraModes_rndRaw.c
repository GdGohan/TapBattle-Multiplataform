static uint32_t ExtraModes_rndRaw(void) {
    uint32_t x = ExtraModes_rndState;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    return (ExtraModes_rndState = x);
}
