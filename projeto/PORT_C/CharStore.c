/* j2c v4: CharStore */
#include "j2c_all.h"

static int CharStore_cmpId(const void *a, const void *b);

static int CharStore_cmpId(const void *a, const void *b) {
    const CatalogEntry *x = *(CatalogEntry * const *)a, *y = *(CatalogEntry * const *)b;
    return (x ? x->id : 0) - (y ? y->id : 0);
}


bool CharStore_loaded;
bool CharStore_pause;
void CharStore___init(CharStore *self) {
    if (!self) return;
}

CharStore *CharStore_new(void) {
    CharStore *self = (CharStore *)J2C_OBJECT_CALLOC(1, sizeof(CharStore));
    if (!self) return NULL;
    self->__cls = CharStore_CLSID;
    self->selectItemIndex = 0;
    self->tintedDrawable = J2C_NEWARR(Drawable *, 9);
    CharStore___init(self);
    return self;
}

/* parcial: 3 TODO */
int32_t CharStore_id(CharStore *self, const char * n) {
    return J2C_TODO("metodo de objeto sem tipo", "getIdentifier");
}

/* parcial: 3 TODO */
int32_t CharStore_layout(CharStore *self, const char * n) {
    return J2C_TODO("metodo de objeto sem tipo", "getIdentifier");
}

/* parcial: 3 TODO */
int32_t CharStore_drawable(CharStore *self, const char * n) {
    return J2C_TODO("metodo de objeto sem tipo", "getIdentifier");
}

/* parcial: 1 TODO */
void CharStore_onPause(CharStore *self) {
    J2C_TODO("super sem base traduzida");
    (CharStore_pause = true);
}

/* parcial: 1 TODO */
void CharStore_onResume(CharStore *self) {
    J2C_TODO("super sem base traduzida");
    if (CharStore_pause) {
        {
        CharStore_loadCharacters(self);
        CharStore_loadCards(self);
        CharStore_mergeCatalogs(self);
        (CharStore_pause = false);
        }
    }
}

/* parcial: 17 TODO */
void CharStore_onCreate(CharStore *self, Bundle * b) {
    J2C_TODO("super sem base traduzida");
    J2C_TODO("metodo desconhecido", "requestWindowFeature");
    if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= 19)) {
        {
        J2C_TODO("metodo de objeto sem tipo", "setFlags");
        J2C_TODO("metodo de objeto sem tipo", "setSystemUiVisibility");
        }
    }
    if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") >= 28)) {
        {
        J2C_TODO("metodo de objeto sem tipo", "setFlags");
        (J2C_TODO("campo de objeto sem tipo", "layoutInDisplayCutoutMode") = 1);
        }
    }
    J2C_TODO("metodo desconhecido", "setContentView");
    CharStore_ViewSetEvent(self);
    CharStore_loadCharacters(self);
    CharStore_loadCards(self);
    CharStore_mergeCatalogs(self);
    (CharStore_loaded = true);
}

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

/* parcial: 1 TODO */
void CharStore_updateZeniDisplay(CharStore *self) {
    J2C_TODO("metodo desconhecido", "runOnUiThread");
}

/* parcial: 5 TODO */
void CharStore_ViewSetEvent(CharStore *self) {
    (self->tvZeni = TextView_new(self));
    TextView_setTextColor(self->tvZeni, 4294967295);
    TextView_setTextSize(self->tvZeni, 16.0f);
    View_setPadding(self->tvZeni, 16, 0, 0, 0);
    CharStore_updateZeniDisplay(self);
    Button * btnBonus = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById")));
    View_setOnClickListener(btnBonus, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(CharStore_anon4_new(self)));
    Button * online = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById")));
    View_setOnClickListener(online, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(CharStore_anon5_new(self)));
    Button * btnBack = ((Button *)(J2C_TODO("metodo desconhecido", "findViewById")));
    View_setOnClickListener(btnBack, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(CharStore_anon6_new(self)));
    ViewGroup * parent = ((ViewGroup *)(View_getParent(btnBack)));
    if ((parent != NULL)) {
        {
        int32_t btnIndex = J2C_TODO("API externa sem esse metodo", "ViewGroup.indexOfChild");
        ViewGroup_addView(parent, self->tvZeni, (btnIndex - 1));
        }
    }
}

/* parcial: 5 TODO */
void CharStore_getAward(CharStore *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    const char * todayUtc = CharStore_getUtcDateOffline();
    SharedPreferences * prefs = J2C_TODO("metodo desconhecido", "getSharedPreferences");
    const char * lastDate = SharedPreferences_getString(prefs, "last_bonus_date", "");
    if ((!Str_eq(todayUtc, lastDate))) {
        {
        (TCBManajer_Zeni = (lround(((TCBManajer_Zeni + 0.2) * 100.0)) / 100.0));
        Utility_saveZeni(TCBManajer_Zeni);
        J2C_TODO("metodo de objeto sem tipo", "apply");
        CharStore_updateZeniDisplay(self);
        Utility_showToast__1("Daily bonus collected: 0.2 Ƶ!");
        }
    } else {
        {
        Utility_showToast__1("Daily bonus already collected!");
        }
    }
}

/* parcial: 15 TODO */
const char * CharStore_getUtcDate(void) {
    URL * url = J2C_TODO("new de classe externa", "URL");
    HttpURLConnection * conn = ((HttpURLConnection *)(J2C_TODO("metodo de objeto externo", "URL.openConnection")));
    J2C_TODO("metodo de objeto externo", "HttpURLConnection.connect");
    const char * dateHeader = J2C_TODO("metodo de objeto externo", "HttpURLConnection.getHeaderField");
    SimpleDateFormat * sdf = SimpleDateFormat_newLocale("EEE, dd MMM yyyy HH:mm:ss z", J2C_TODO("campo de objeto sem tipo", "US"));
    J2C_TODO("API externa sem esse metodo", "SimpleDateFormat.setTimeZone");
    Date * date = J2C_TODO("API externa sem esse metodo", "SimpleDateFormat.parse");
    SimpleDateFormat * out = SimpleDateFormat_newLocale("yyyy-MM-dd", J2C_TODO("campo de objeto sem tipo", "US"));
    J2C_TODO("API externa sem esse metodo", "SimpleDateFormat.setTimeZone");
    return SimpleDateFormat_format(out, date);
}

/* parcial: 6 TODO */
const char * CharStore_getUtcDateOffline(void) {
    SimpleDateFormat * sdf = SimpleDateFormat_newLocale("yyyy-MM-dd", J2C_TODO("campo de objeto sem tipo", "US"));
    J2C_TODO("API externa sem esse metodo", "SimpleDateFormat.setTimeZone");
    return SimpleDateFormat_format(sdf, J2C_TODO("new de classe externa", "Date"));
}

/* parcial: 8 TODO */
void CharStore_loadCharacters(CharStore *self) {
    J2CList * descList = CharStore_loadDescriptions(self);
    J2CList * priceList = CharStore_loadCharValues(self);
    J2CList * list = J2CList_new();
    int32_t count = touhouflowerstap_totalchars;
    TCBManajer * tcbm = GlobalWork_getTCBM(Utility_GetGlobalWork());
    for (int32_t i = 0; (i < count); (i++)) {
        {
        int32_t id = i;
        const char * num = Utility_InttoString(2, i);
        CatalogEntry * ce = CatalogEntry_new();
        (ce->isCard = false);
        (ce->id = id);
        (ce->unlocked = TCBManajer_isCharUnlocked(tcbm, ce->id));
        const char * str = J2C_concat(J2C_concat("Store/char", num), ".png");
        File * icBg = AndroidData_getFile(self, "Store/icBg.png");
        if ((!File_exists(icBg))) {
            {
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_IOException };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    Utility_writeDataFile__0(self, "Store/icBg.png", Utility_getBytes(J2C_TODO("metodo de objeto sem tipo", "open")), false);
                    J2C_ex_pop(&j2c_tf1);
                } else {
                    void *j2c_te1 = j2c_tf1.exc;
                    if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                        void * e = j2c_te1;
                        (void)e;
                    }
                }
            }
            }
        }
        File * icFg = AndroidData_getFile(self, "Store/icFg.png");
        if ((!File_exists(icFg))) {
            {
            {
                J2CExFrame j2c_tf2;
                static const int32_t j2c_tc2[] = { J2C_EX_IOException };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    Utility_writeDataFile__0(self, "Store/icFg.png", Utility_getBytes(J2C_TODO("metodo de objeto sem tipo", "open")), false);
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    if (J2C_ex_is(j2c_te2, J2C_EX_IOException)) {
                        void * e = j2c_te2;
                        (void)e;
                    }
                }
            }
            }
        }
        File * ic = AndroidData_getFile(self, str);
        if ((!File_exists(ic))) {
            {
            {
                J2CExFrame j2c_tf3;
                static const int32_t j2c_tc3[] = { J2C_EX_IOException };
                J2C_ex_push(&j2c_tf3, j2c_tc3, 1);
                if (setjmp(j2c_tf3.jb) == 0) {
                    Utility_writeDataFile__0(self, str, Utility_getBytes(J2C_TODO("metodo de objeto sem tipo", "open")), false);
                    J2C_ex_pop(&j2c_tf3);
                } else {
                    void *j2c_te3 = j2c_tf3.exc;
                    if (J2C_ex_is(j2c_te3, J2C_EX_IOException)) {
                        void * e = j2c_te3;
                        (void)e;
                    }
                }
            }
            }
        }
        if (((File_exists(ic) && File_exists(icBg)) && File_exists(icFg))) {
            {
            Bitmap * iconBitmap = BitmapFactory_decodeFile(File_getAbsolutePath(ic), NULL);
            Bitmap * baseBitmap = BitmapFactory_decodeFile(File_getAbsolutePath(icBg), NULL);
            Bitmap * fgBitmap = BitmapFactory_decodeFile(File_getAbsolutePath(icFg), NULL);
            (baseBitmap = Bitmap_createScaledBitmap(baseBitmap, Bitmap_getWidth(iconBitmap), Bitmap_getHeight(iconBitmap), true));
            (fgBitmap = Bitmap_createScaledBitmap(fgBitmap, Bitmap_getWidth(iconBitmap), Bitmap_getHeight(iconBitmap), true));
            Bitmap * combined = Bitmap_createBitmap(Bitmap_getWidth(iconBitmap), Bitmap_getHeight(iconBitmap), Bitmap_Config_ARGB_8888);
            Canvas * canvas = Canvas_new(combined);
            Canvas_drawBitmap(canvas, baseBitmap, 0, 0, NULL);
            Canvas_drawBitmap(canvas, iconBitmap, 0, 0, NULL);
            Canvas_drawBitmap(canvas, fgBitmap, 0, 0, NULL);
            (ce->icon = combined);
            }
        }
        if ((id < J2CList_size(descList))) {
            (str = ((const char *)(J2CList_get(descList, id))));
        } else {
            (str = J2C_concat(J2C_concat(J2C_concat("Char", Str_valueOfI((int32_t)(ce->id))), "|"), str));
        }
        const char * * parts = Str_split(str, "\\|");
        (ce->name = J2C_strkeep(parts[0]));
        (ce->description = J2C_strkeep(((J2C_ALEN(parts) > 1) ? parts[1] : parts[0])));
        (ce->price = ((id < J2CList_size(priceList)) ? J2C_unboxd(J2CList_get(priceList, id)) : 0));
        J2CList_add(list, (void *)(ce));
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "sort");
    (self->CHAR_CATALOG = J2CList_toArray(list));
}

/* parcial: 8 TODO */
void CharStore_loadCards(CharStore *self) {
    J2CList * descList = CharStore_loadDescriptions2(self);
    J2CList * priceList = CharStore_loadCardValues(self);
    J2CList * list = J2CList_new();
    TCBManajer * tcbm = GlobalWork_getTCBM(Utility_GetGlobalWork());
    int32_t count = (touhouflowerstap_countCardFilesInAssets(Utility_activ) + touhouflowerstap_countCardFiles(Utility_activ));
    for (int32_t i = 1; (i < count); (i++)) {
        {
        int32_t id = i;
        const char * num = Utility_InttoString(3, i);
        if (((id < 46) || (id >= (J2CList_size(descList) + 46)))) {
            continue;
        }
        CatalogEntry * ce = CatalogEntry_new();
        (ce->isCard = true);
        (ce->id = id);
        (ce->unlocked = TCBManajer_isCardUnlocked(tcbm, id));
        const char * str = J2C_concat(J2C_concat("Store/card", num), ".png");
        File * icBg = AndroidData_getFile(self, "Store/icBg.png");
        if ((!File_exists(icBg))) {
            {
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_IOException };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    Utility_writeDataFile__0(self, "Store/icBg.png", Utility_getBytes(J2C_TODO("metodo de objeto sem tipo", "open")), false);
                    J2C_ex_pop(&j2c_tf1);
                } else {
                    void *j2c_te1 = j2c_tf1.exc;
                    if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                        void * e = j2c_te1;
                        (void)e;
                    }
                }
            }
            }
        }
        File * icFg = AndroidData_getFile(self, "Store/icFg.png");
        if ((!File_exists(icFg))) {
            {
            {
                J2CExFrame j2c_tf2;
                static const int32_t j2c_tc2[] = { J2C_EX_IOException };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    Utility_writeDataFile__0(self, "Store/icFg.png", Utility_getBytes(J2C_TODO("metodo de objeto sem tipo", "open")), false);
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    if (J2C_ex_is(j2c_te2, J2C_EX_IOException)) {
                        void * e = j2c_te2;
                        (void)e;
                    }
                }
            }
            }
        }
        File * ic = AndroidData_getFile(self, str);
        if ((!File_exists(ic))) {
            {
            {
                J2CExFrame j2c_tf3;
                static const int32_t j2c_tc3[] = { J2C_EX_IOException };
                J2C_ex_push(&j2c_tf3, j2c_tc3, 1);
                if (setjmp(j2c_tf3.jb) == 0) {
                    Utility_writeDataFile__0(self, str, Utility_getBytes(J2C_TODO("metodo de objeto sem tipo", "open")), false);
                    J2C_ex_pop(&j2c_tf3);
                } else {
                    void *j2c_te3 = j2c_tf3.exc;
                    if (J2C_ex_is(j2c_te3, J2C_EX_IOException)) {
                        void * e = j2c_te3;
                        (void)e;
                    }
                }
            }
            }
        }
        if (((File_exists(ic) && File_exists(icBg)) && File_exists(icFg))) {
            {
            Bitmap * iconBitmap = BitmapFactory_decodeFile(File_getAbsolutePath(ic), NULL);
            Bitmap * baseBitmap = BitmapFactory_decodeFile(File_getAbsolutePath(icBg), NULL);
            Bitmap * fgBitmap = BitmapFactory_decodeFile(File_getAbsolutePath(icFg), NULL);
            (baseBitmap = Bitmap_createScaledBitmap(baseBitmap, Bitmap_getWidth(iconBitmap), Bitmap_getHeight(iconBitmap), true));
            (fgBitmap = Bitmap_createScaledBitmap(fgBitmap, Bitmap_getWidth(iconBitmap), Bitmap_getHeight(iconBitmap), true));
            Bitmap * combined = Bitmap_createBitmap(Bitmap_getWidth(iconBitmap), Bitmap_getHeight(iconBitmap), Bitmap_Config_ARGB_8888);
            Canvas * canvas = Canvas_new(combined);
            Canvas_drawBitmap(canvas, baseBitmap, 0, 0, NULL);
            Canvas_drawBitmap(canvas, iconBitmap, 0, 0, NULL);
            Canvas_drawBitmap(canvas, fgBitmap, 0, 0, NULL);
            (ce->icon = combined);
            }
        }
        if (((id >= 46) && (id < (J2CList_size(descList) + 46)))) {
            {
            const char * * parts = Str_split(((const char *)(J2CList_get(descList, (id - 46)))), "\\|");
            (ce->name = J2C_strkeep(parts[0]));
            (ce->description = J2C_strkeep(((J2C_ALEN(parts) > 1) ? parts[1] : parts[0])));
            }
        }
        (ce->price = (((id >= 46) && (id < (J2CList_size(priceList) + 46))) ? J2C_unboxd(J2CList_get(priceList, (id - 46))) : 0));
        J2CList_add(list, (void *)(ce));
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "sort");
    (self->CARD_CATALOG = J2CList_toArray(list));
}

/* completo: 0 TODO */
ThreePartDrawable * CharStore_cloneThreePart(CharStore *self, ThreePartDrawable * d) {
    return ThreePartDrawable_new(ThreePartDrawable_getBp(d)[0], ThreePartDrawable_getBp(d)[1], ThreePartDrawable_getBp(d)[2]);
}

/* parcial: 2 TODO */
Drawable * CharStore_copyDrawable(CharStore *self, Drawable * drawable, LinearLayout * row) {
    if ((drawable == NULL)) {
        return NULL;
    }
    int32_t width = Drawable_getIntrinsicWidth(drawable);
    int32_t height = Drawable_getIntrinsicHeight(drawable);
    if ((width <= 0)) {
        (width = View_getWidthWithUnused(row, NULL));
    }
    if ((height <= 0)) {
        (height = j2c_virt_getHeight_0((void *)(row)));
    }
    if ((width <= 0)) {
        (width = 1);
    }
    if ((height <= 0)) {
        (height = 1);
    }
    Bitmap * bitmap = Bitmap_createBitmap(width, height, Bitmap_Config_ARGB_8888);
    Canvas * canvas = Canvas_new(bitmap);
    J2C_TODO("API externa sem esse metodo", "Drawable.setBounds");
    Drawable_drawSimple(drawable, canvas);
    return BitmapDrawable_newResources(J2C_TODO("metodo desconhecido", "getResources"), bitmap);
}

/* parcial: 3 TODO */
Drawable * CharStore_tintDrawable(CharStore *self, Drawable * drawable, int32_t color, LinearLayout * row) {
    if ((drawable == NULL)) {
        return NULL;
    }
    int32_t width = Drawable_getIntrinsicWidth(drawable);
    int32_t height = Drawable_getIntrinsicHeight(drawable);
    if ((width <= 0)) {
        (width = View_getWidthWithUnused(row, NULL));
    }
    if ((height <= 0)) {
        (height = j2c_virt_getHeight_0((void *)(row)));
    }
    if ((width <= 0)) {
        (width = 1);
    }
    if ((height <= 0)) {
        (height = 1);
    }
    Bitmap * bitmap = Bitmap_createBitmap(width, height, Bitmap_Config_ARGB_8888);
    Canvas * canvas = Canvas_new(bitmap);
    J2C_TODO("API externa sem esse metodo", "Drawable.setBounds");
    Drawable_drawSimple(drawable, canvas);
    float * hue = J2C_NEWARR(float, 3);
    Color_colorToHSV(color, hue);
    int32_t * pixels = J2C_NEWARR(int32_t, (width * height));
    Bitmap_getPixels(bitmap, pixels, 0, width, 0, 0, width, height);
    float * hsv = J2C_NEWARR(float, 3);
    for (int32_t i = 0; (i < J2C_ALEN(pixels)); (i++)) {
        {
        int32_t alpha = J2C_TODO("API externa sem stub", "Color.alpha");
        Color_colorToHSV(pixels[i], hsv);
        (hsv[0] = hue[0]);
        (pixels[i] = Color_HSVToColor(alpha, hsv));
        }
    }
    Bitmap_setPixels(bitmap, pixels, 0, width, 0, 0, width, height);
    return BitmapDrawable_newResources(J2C_TODO("metodo desconhecido", "getResources"), bitmap);
}

/* completo: 0 TODO */
int32_t CharStore_getPriceColorSlot(CharStore *self, double price) {
    if ((price == 0)) {
        return 1;
    }
    if (((price >= 1) && (price <= 2))) {
        return 2;
    }
    if (((price >= 7) && (price <= 10))) {
        return 3;
    }
    if (((price >= 11) && (price <= 20))) {
        return 4;
    }
    if (((price >= 21) && (price <= 49))) {
        return 5;
    }
    if ((price >= 50)) {
        return 6;
    }
    if ((price < 0)) {
        return 7;
    }
    return 0;
}

/* completo: 0 TODO */
int32_t CharStore_getPriceColor(CharStore *self, double price) {
    if ((price == 0)) {
        return 4294967295;
    }
    if (((price >= 1) && (price <= 2))) {
        return 4278255360;
    }
    if (((price >= 7) && (price <= 10))) {
        return 4294967040;
    }
    if (((price >= 11) && (price <= 20))) {
        return 0xFF8C00;
    }
    if (((price >= 21) && (price <= 49))) {
        return 0x8C001C;
    }
    if ((price >= 50)) {
        return 0x7700FF;
    }
    if ((price < 0)) {
        return 4294901760;
    }
    return (-1);
}

/* completo: 0 TODO */
J2CList * CharStore_loadDescriptions(CharStore *self) {
    J2CList * out = J2CList_new();
    File * txt = AndroidData_getFile(self, "Store/CharDescription.txt");
    if ((!File_exists(txt))) {
        return out;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(txt));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                J2CList_add(out, (void *)(J2C_strkeep(Str_trim(line))));
                }
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    return out;
}

/* completo: 0 TODO */
J2CList * CharStore_loadDescriptions2(CharStore *self) {
    J2CList * out = J2CList_new();
    File * txt = AndroidData_getFile(self, "Store/CardDescription.txt");
    if ((!File_exists(txt))) {
        return out;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(txt));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                J2CList_add(out, (void *)(J2C_strkeep(Str_trim(line))));
                }
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    return out;
}

/* completo: 0 TODO */
J2CList * CharStore_loadCharValues(CharStore *self) {
    J2CList * out = J2CList_new();
    File * txt = AndroidData_getFile(self, "Store/CharValues.txt");
    if ((!File_exists(txt))) {
        return out;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(txt));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_Exception };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        J2CList_add(out, J2C_boxd(((double)(J2C_parseDouble((const char *)(Str_trim(line)))))));
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                            void * e = j2c_te2;
                            (void)e;
                            J2CList_add(out, J2C_boxd(0.0));
                        }
                    }
                }
                }
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    return out;
}

/* completo: 0 TODO */
J2CList * CharStore_loadCardValues(CharStore *self) {
    J2CList * out = J2CList_new();
    File * txt = AndroidData_getFile(self, "Store/CardValues.txt");
    if ((!File_exists(txt))) {
        return out;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(txt));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_Exception };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        J2CList_add(out, J2C_boxd(((double)(J2C_parseDouble((const char *)(Str_trim(line)))))));
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                            void * e = j2c_te2;
                            (void)e;
                            J2CList_add(out, J2C_boxd(0.0));
                        }
                    }
                }
                }
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    return out;
}

/* parcial: 1 TODO */
void CharStore_forceUnlock(CharStore *self, CatalogEntry * ce) {
    if ((TCBManajer_Zeni < ce->price)) {
        {
        Toast_show(Toast_makeText(self, "Not enough zeni.", 0));
        return;
        }
    }
    (TCBManajer_Zeni = (lround(((TCBManajer_Zeni - ce->price) * 100.0)) / 100.0));
    TCBManajer * tcbm = GlobalWork_getTCBM(Utility_GetGlobalWork());
    TCBManajer_UnlockCharFromZeni(tcbm, ce->id);
    (ce->unlocked = true);
    Utility_saveZeni(TCBManajer_Zeni);
    Utility_loadZeni();
    CharStore_updateZeniDisplay(self);
    J2C_TODO("metodo inexistente", "ItemdataAdapter.notifyDataSetChanged");
    Toast_show(Toast_makeText(self, "Character Unlocked.", 0));
}

/* parcial: 1 TODO */
void CharStore_unlockCard(CharStore *self, CatalogEntry * ce) {
    if ((TCBManajer_Zeni < ce->price)) {
        {
        Toast_show(Toast_makeText(self, "Not enough zeni.", 0));
        return;
        }
    }
    (TCBManajer_Zeni = (lround(((TCBManajer_Zeni - ce->price) * 100.0)) / 100.0));
    TCBManajer * tcbm = GlobalWork_getTCBM(Utility_GetGlobalWork());
    TCBManajer_UnlockCardFromZeni(tcbm, ce->id);
    (ce->unlocked = true);
    Utility_saveZeni(TCBManajer_Zeni);
    Utility_loadZeni();
    CharStore_updateZeniDisplay(self);
    J2C_TODO("metodo inexistente", "ItemdataAdapter.notifyDataSetChanged");
    Toast_show(Toast_makeText(self, "Card Unlocked.", 0));
}

/* parcial: 2 TODO */
void CharStore_onClick(CharStore *self, View * v) {
    if ((J2C_TODO("API externa sem esse metodo", "View.getId") == CharStore_id(self, "item_listview"))) {
        J2C_TODO("metodo desconhecido", "finish");
    }
}

/* parcial: 2 TODO */
void CharStore_saveFile(CharStore *self, File * file, const char * str) {
    if ((!File_exists(file))) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                Utility_writeDataFile__0(self, str, Utility_getBytes(J2C_TODO("metodo de objeto sem tipo", "open")), false);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                }
            }
        }
        }
    }
}

/* parcial: 3 TODO */
int32_t CharStore_dp(CharStore *self, int32_t v) {
    return ((int32_t)(((intptr_t)(v) * (intptr_t)(J2C_TODO("campo de objeto sem tipo", "density")))));
}

