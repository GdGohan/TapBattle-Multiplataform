int32_t SagaCarouselView_getChildDrawingOrder(SagaCarouselView *self, int32_t childCount, int32_t i) {
    if ((childCount == 0)) {
        return i;
    }
    void * * order = J2C_NEWARR(void *, childCount);
    for (int32_t j = 0; (j < childCount); (j++)) {
        {
        (order[j] = j);
        }
    }
    J2C_sortPtrs((void **)(order), (int32_t)J2C_ALEN(order), (J2CCmpFn)SagaCarouselView_anon1_compare, (void *)SagaCarouselView_anon1_new(self, childCount), J2C_K_INT);
    return order[i];
}
