const char * BinBuilder_readText(const char * path) {
    File * file = File_new(path);
    if ((!File_exists(file))) {
        return "";
    }
    J2CSB * sb = J2CSB_new();
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        BufferedReader * br = BufferedReader_new(InputStreamReader_new(FileInputStream_new(file), "UTF-8"));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(br)) != NULL)) {
            {
            J2CSB_append(J2CSB_append(sb, line), "\n");
            }
        }
        BufferedReader_close(br);
    }
    return J2CSB_str(sb);
}
