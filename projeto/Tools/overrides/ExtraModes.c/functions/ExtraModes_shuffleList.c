static void ExtraModes_shuffleList(J2CList * l) {
    for (int32_t i = J2CList_size(l); i > 1; i--) {
        int32_t j = ExtraModes_rndInt(i);
        void *t = J2CList_get(l, i - 1);
        J2CList_set(l, i - 1, J2CList_get(l, j));
        J2CList_set(l, j, t);
    }
}
