void Compiler_waitForExtraction(Compiler *self, const char * pacName) {
    File * folder = File_new2(J2C_concat(Compiler_MainPath, Compiler_sufix), pacName);
    for (int32_t attempts = 0; (attempts < 50); (attempts++)) {
        {
        const char * * children = File_list(folder);
        if (((File_isDirectory(folder) && (children != NULL)) && (J2C_ALEN(children) > 0))) {
            return;
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        Thread_sleep(100);
        }
    }
    LogUtil_log(J2C_concat(J2C_concat(J2C_concat("Compiler: a extração de ", pacName), ".pac não gerou arquivos em "), File_getAbsolutePath(folder)));
}
