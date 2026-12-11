/* completo: 0 TODO */
int8_t * hdatGD_bdHDAT161(const char * block, ErrorReporter * reporter) {
    ByteArrayOutputStream * baos = ByteArrayOutputStream_new();
    Pattern * p = Pattern_compile("\\$SND_(\\d+):\\s*\\{\\$id:\\s*(-?[\\d.]+),\\s*\\$loop:\\s*(-?[\\d.]+)\\}");
    Matcher * m = Pattern_matcher(p, block);
    while (Matcher_find(m)) {
        {
        const char * label = J2C_concat("$SND_", Matcher_group(m, 1));
        void * id = hdatGD_checkedRawGroup(Matcher_group(m, 2), J2C_concat(label, "/$id"), 161, (-1), 254, reporter, Matcher_group(m, NULL));
        void * loop = hdatGD_checkedRawGroup(Matcher_group(m, 3), J2C_concat(label, "/$loop"), 161, 0, 1, reporter, Matcher_group(m, NULL));
        /* Integer cru: 0 e NULL sao o mesmo ponteiro; "$id: 0" (valido) nao pode virar "ausente" (-1). Ausente de verdade = texto nao numerico (ja reportado). */
        const char * idTxt = Str_trim(Matcher_group(m, 2));
        int32_t idVal = ((id != NULL) ? (J2C_unboxi(id) + 1) : ((Str_eq(idTxt, "0") || Str_eq(idTxt, "-0")) ? 1 : 0));
        ByteArrayOutputStream_writeArray(baos, (idVal & 0xFF));
        ByteArrayOutputStream_writeArray(baos, ((intptr_t)(((loop != NULL) ? loop : 0)) & (intptr_t)(0xFF)));
        }
    }
    return ByteArrayOutputStream_toByteArray(baos);
}
