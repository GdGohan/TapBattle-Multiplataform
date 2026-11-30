bool GameData_isZipFast(File * file) {
    /* J2C_REVIEW: try/catch aproximado */
    {
        FileInputStream * fis = FileInputStream_new(file);
        int8_t * header = J2C_NEWARR(int8_t, 4);
        if ((InputStream_readArray(&fis->in, (uint8_t *)header) != 4)) {
            bool j2c_return_1 = false;
            FileInputStream_close(fis);
            return j2c_return_1;
        }
        bool j2c_return_2 = ((((header[0] == 0x50) && (header[1] == 0x4B)) && (header[2] == 0x03)) && (header[3] == 0x04));
        FileInputStream_close(fis);
        return j2c_return_2;
        FileInputStream_close(fis);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}
