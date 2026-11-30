void CharStore_mergeCatalogs(CharStore *self) {
    /* Java: copia CHAR_CATALOG e CARD_CATALOG, ordena cada um por id e junta (personagens primeiro). */
    int32_t nc = (int32_t)J2C_ALEN(self->CHAR_CATALOG), nk = (int32_t)J2C_ALEN(self->CARD_CATALOG);
    CatalogEntry * * all = J2C_NEWARR(CatalogEntry *, (nc + nk));
    if (nc > 0) { memcpy(all, self->CHAR_CATALOG, (size_t)nc * sizeof(*all)); qsort(all, (size_t)nc, sizeof(*all), CharStore_cmpId); }
    if (nk > 0) { memcpy(all + nc, self->CARD_CATALOG, (size_t)nk * sizeof(*all)); qsort(all + nc, (size_t)nk, sizeof(*all), CharStore_cmpId); }
    (self->ALL_CATALOG = all);
    (self->adapter = ItemdataAdapter_new(self, self, self->ALL_CATALOG));
    ListView * lv = ((ListView *)(J2C_TODO("metodo desconhecido", "findViewById")));
    ListView_setAdapter(lv, self->adapter);
    ListView_setOnItemClickListener(lv, J2C_TODO("instancia externa indisponivel", "BluetoothSearch"), NULL);
}
