/* No Android os sprites vem de assets/menu; nos ports eles ficam em files/menu. */
Bitmap * MenuSkin_load(Context * c, const char * name) {
    File * f = AndroidData_getFile(c, J2C_concat(J2C_concat("Config/menu/", name), ".png"));
    if (!File_isFile(f)) { f = AndroidData_getFile(c, J2C_concat(J2C_concat("menu/", name), ".png")); }
    return File_isFile(f) ? BitmapFactory_decodeFile(File_getAbsolutePath(f), NULL) : NULL;
}
