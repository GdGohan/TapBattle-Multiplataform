static int CharStore_cmpId(const void *a, const void *b) {
    const CatalogEntry *x = *(CatalogEntry * const *)a, *y = *(CatalogEntry * const *)b;
    return (x ? x->id : 0) - (y ? y->id : 0);
}
