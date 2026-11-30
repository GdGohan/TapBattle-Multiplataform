int32_t NewMenu_originX(void) {
    return ((NewMenu_areaX != INT32_MIN) ? NewMenu_areaX : ((480 - NewMenu_layoutW) / 2));
}
