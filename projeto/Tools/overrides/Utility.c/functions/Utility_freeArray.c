void Utility_freeArray(void * array) {
    /* Java: no-op (GC). Port C: devolve na hora um array temporario de J2C_arrnew (J2C_mem_free ignora ponteiro alheio). */
    J2C_arrfree(array);
}
