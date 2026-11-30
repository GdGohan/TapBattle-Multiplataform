bool AndroidData_isDirectoryNotEmpty(AndroidData *self, Uri * uri, ContentResolver * contentResolver) {
    char scheme[16];
    if ((uri != NULL) && Uri_getScheme(uri, scheme, sizeof(scheme)) && Str_eq(scheme, "content")) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        {
            Cursor * cursor = J2C_TODO("API externa sem esse metodo", "ContentResolver.query");
            if (((cursor != NULL) && J2C_TODO("metodo de objeto externo", "Cursor.moveToFirst"))) {
                {
                bool j2c_return_1 = (J2C_TODO("metodo de objeto externo", "Cursor.getCount") > 0);
                J2C_TODO("close de recurso sem stub", "Cursor");
                return j2c_return_1;
                }
            }
            J2C_TODO("close de recurso sem stub", "Cursor");
        }
        }
    }
    return false;
}
