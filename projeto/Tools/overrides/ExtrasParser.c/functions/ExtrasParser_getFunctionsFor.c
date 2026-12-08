J2CList * ExtrasParser_getFunctionsFor(MptInstance * mpt) {
    J2CList * list = ((J2CList *)(J2CMap_get(ExtrasParser__pending, ((const void *)(mpt)))));
    return ((list != NULL) ? list : J2C_TODO("metodo desconhecido", "Collections"));
}
