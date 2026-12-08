void ExtrasParser_handleLine(const char * t, MptInstance * currentMpt) {
    if ((currentMpt == NULL)) {
        return;
    }
    if ((ExtrasParser__accumulating == NULL)) {
        {
        (ExtrasParser__accumulating = J2CSB_new());
        (ExtrasParser__accumulatingMpt = currentMpt);
        (ExtrasParser__braceDepth = 0);
        }
    }
    J2CSB_appendC(J2CSB_append(ExtrasParser__accumulating, t), ' ');
    for (int32_t i = 0; (i < Str_len(t)); (i++)) {
        {
        uint16_t c = Str_charAt(t, i);
        if ((c == '{')) {
            (ExtrasParser__braceDepth++);
        } else if ((c == '}')) {
            (ExtrasParser__braceDepth--);
        }
        }
    }
    if ((ExtrasParser__braceDepth <= 0)) {
        {
        const char * fullBlock = J2CSB_str(ExtrasParser__accumulating);
        (ExtrasParser__accumulating = NULL);
        MptInstance * targetMpt = ExtrasParser__accumulatingMpt;
        (ExtrasParser__accumulatingMpt = NULL);
        if (Str_contains(fullBlock, "$VID:{")) {
            {
            ExtrasParser_handleVidLine(fullBlock, targetMpt);
            }
        } else if (Str_contains(fullBlock, "$GIF:{")) {
            {
            ExtrasParser_handleGifLine(fullBlock, targetMpt);
            }
        }
        }
    }
}
