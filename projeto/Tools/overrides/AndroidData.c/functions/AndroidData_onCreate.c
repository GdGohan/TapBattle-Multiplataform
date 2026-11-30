void AndroidData_onCreate(AndroidData *self, Bundle * savedInstanceState) {
    J2C_TODO("super sem base traduzida");
    bool tv = AndroidData_isAndroidTV(self);
    (AndroidData_Android14 = (Str_eq(AndroidData_Android, "yes14") || tv));
    (AndroidData_privatem = Str_eq(AndroidData_privatee, "yepriv"));
    (AndroidData_privatem2 = Str_eq(AndroidData_privatee2, "customclpriv"));
    (AndroidData_assets = Str_eq(AndroidData_assetsString, "yesAs"));
    if ((!AndroidData_Android14)) {
        {
        if (((J2C_TODO("metodo desconhecido", "checkSelfPermission") == (-1)) || (J2C_TODO("metodo desconhecido", "checkSelfPermission") == (-1)))) {
            {
            J2C_TODO("metodo desconhecido", "requestPermissions");
            }
        }
        if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= J2C_TODO("campo de objeto sem tipo", "Q"))) {
            {
            if ((J2C_TODO("metodo desconhecido", "checkSelfPermission") == (-1))) {
                {
                J2C_TODO("metodo desconhecido", "requestPermissions");
                }
            }
            }
        }
        }
    }
    if (AndroidData_Android14) {
        {
        SharedPreferences * prefs = J2C_TODO("metodo desconhecido", "getSharedPreferences");
        const char * uriString = SharedPreferences_getString(prefs, AndroidData_KEY_URI, NULL);
        if ((uriString != NULL)) {
            {
            (self->uriPermitida = Uri_parse(uriString));
            }
        }
        File * dir = (tv ? J2C_TODO("metodo desconhecido", "getExternalFilesDir") : (File *)0);
        if (((dir != NULL) && File_exists(dir))) {
            {
            File * * files = File_listFiles(dir);
            if (((files != NULL) && (J2C_ALEN(files) > 0))) {
                {
                (AndroidData_sucesso = true);
                }
            }
            }
        }
        }
    } else {
        (AndroidData_sucesso = true);
    }
    if ((AndroidData_Android14 && (!AndroidData_sucesso))) {
        {
        AndroidData_verificarArquivos(self);
        }
    }
    if (AndroidData_sucesso) {
        {
        AndroidData_startActivity(self);
        }
    }
}
