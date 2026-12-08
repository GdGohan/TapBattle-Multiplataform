/* j2c v4: ModLoader */
#include "j2c_all.h"

File * ModLoader_dir;
const char * ModLoader_active;
bool ModLoader_chosen;
const char * ModLoader_CHOICE_FILE;
const char * ModLoader_DEFAULT_ICON;
const char * ModLoader_BACKGROUND;
J2CList * ModLoader_mods;
void ModLoader___init(ModLoader *self) {
    if (!self) return;
}

ModLoader *ModLoader_new(void) {
    ModLoader *self = (ModLoader *)J2C_OBJECT_CALLOC(1, sizeof(ModLoader));
    if (!self) return NULL;
    self->__cls = ModLoader_CLSID;
    ModLoader___init(self);
    return self;
}

/* Mod primeiro; em layout raiz Dump + assets, usa assets como fallback. Config herda da base quando não há override. */
/* Mod primeiro; em layout raiz Dump + assets, usa assets como fallback. Config herda da base quando não há override. */
/* Mod primeiro; em layout raiz Dump + assets, usa assets como fallback. Config herda da base quando não há override. */
File * ModLoader_redirect(const char * filename, File * base) {
    File * d = ModLoader_dir;
    if ((d == NULL) || (filename == NULL)) return base;
    const char * n = Str_replace(filename, "\\", "/");
    while (Str_startsWith(n, "/")) n = Str_sub(n, 1);
    if (Str_eq(n, "Mods") || Str_startsWith(n, "Mods/")) return base;
    if (Str_len(n) == 0) return File_new(File_getPath(d));

    File * m = File_new2(d, n);
    if (File_exists(m)) return m;
    File * a = File_new2(d, "assets");
    if (File_isDirectory(a)) {
        File * assetFile = File_new2(a, n);
        if (File_exists(assetFile)) return assetFile;
    }
    if (Str_eq(n, "Config") || Str_startsWith(n, "Config/")) {
        return File_exists(base) ? base : m;
    }
    if (!File_exists(base)) return m;
    return base;
}

/* completo: 0 TODO */
int32_t ModLoader_scan(Context * ctx) {
    J2CList * list = J2CList_new();
    ModEntry * baseMod = ModEntry_new();
    (baseMod->id = "");
    (baseMod->name = J2C_strkeep(ModLoader_tr("Jogo base", "Base game")));
    (baseMod->desc = J2C_strkeep(ModLoader_tr("Sem mod: os arquivos do jogo", "No mod: the game's own files")));
    (baseMod->icon = AndroidData_getBaseFile(ctx, ModLoader_DEFAULT_ICON));
    J2CList_add(list, (void *)(baseMod));
    int32_t volatile count = 0;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * * kids = File_listFiles(AndroidData_getBaseFile(ctx, "Mods"));
            if ((kids != NULL)) {
                {
                J2C_sortPtrs((void **)(kids), (int32_t)J2C_ALEN(kids), (J2CCmpFn)ModLoader_anon1_compare, (void *)ModLoader_anon1_new(), J2C_K_STR);
                for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(kids); j2c_iNone++) {
                    File * k = kids[j2c_iNone];
                    {
                    if (((!File_isDirectory(k)) || Str_startsWith(File_getName(k), "."))) {
                        continue;
                    }
                    J2CList_add(list, (void *)(ModLoader_readMod(ctx, k)));
                    (count++);
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                LogUtil_log(J2C_concat("ModLoader.scan: ", J2C_ex_toString(t)));
            }
        }
    }
    (ModLoader_mods = list);
    return count;
}

/* Mantém Dump/<pack> visível ao Compiler quando está ao lado de assets/. */
/* Mantém Dump/<pack> visível ao Compiler quando está ao lado de assets/. */
/* Mantém Dump/<pack> visível ao Compiler quando está ao lado de assets/. */
File * ModLoader_dataDir(File * folder) {
    File * a = File_new2(folder, "assets");
    File * dump = File_new2(folder, "Dump");
    if (File_isDirectory(a) && File_isDirectory(dump)) return folder;
    return File_isDirectory(a) ? a : folder;
}

/* completo: 0 TODO */
ModEntry * ModLoader_readMod(Context * ctx, File * folder) {
    ModEntry * m = ModEntry_new();
    (m->id = J2C_strkeep(File_getName(folder)));
    (m->name = J2C_strkeep(File_getName(folder)));
    (m->dir = folder);
    const char * volatile iconName = NULL;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * ini = File_new2(folder, "mod.ini");
            if (File_isFile(ini)) {
                {
                BufferedReader * br = BufferedReader_new(InputStreamReader_new(FileInputStream_new(ini), "UTF-8"));
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                const char * volatile line = NULL;
                while (((line = BufferedReader_readLine(br)) != NULL)) {
                    {
                    (line = Str_trim(line));
                    int32_t eq = Str_indexOfC(line, '=');
                    if ((((eq < 0) || Str_startsWith(line, "//")) || Str_startsWith(line, "#"))) {
                        continue;
                    }
                    const char * k = Str_trim(Str_sub2(line, 0, eq));
                    const char * v = Str_trim(Str_sub(line, (eq + 1)));
                    if ((Str_eqIC(k, "Name") && (Str_len(v) > 0))) {
                        (m->name = J2C_strkeep(v));
                    } else if (Str_eqIC(k, "Author")) {
                        (m->author = J2C_strkeep(v));
                    } else if (Str_eqIC(k, "Description")) {
                        (m->desc = J2C_strkeep(v));
                    } else if (Str_eqIC(k, "Icon")) {
                        (iconName = v);
                    }
                    }
                }
                BufferedReader_close(br);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                LogUtil_log(J2C_concat(J2C_concat(J2C_concat("ModLoader mod.ini ", ((const char *)(folder))), ": "), J2C_ex_toString(t)));
            }
        }
    }
    const char * * tries = J2C_ARRLIT(const char *, 5, J2C_strkeep(iconName), "mod_icon.png", "MODICON.PNG", "Config/PSP/MODICON.PNG", "icon.png");
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(tries); j2c_iNone++) {
        const char * t = tries[j2c_iNone];
        {
        if (((t == NULL) || (Str_len(t) == 0))) {
            continue;
        }
        File * f = File_new2(folder, t);
        if ((!File_isFile(f))) {
            (f = File_new2(ModLoader_dataDir(folder), t));
        }
        if (File_isFile(f)) {
            {
            (m->icon = f);
            break;
            }
        }
        }
    }
    if ((m->icon == NULL)) {
        (m->icon = AndroidData_getBaseFile(ctx, ModLoader_DEFAULT_ICON));
    }
    return m;
}

/* completo: 0 TODO */
const char * ModLoader_savedChoice(Context * ctx) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * f = AndroidData_getBaseFile(ctx, ModLoader_CHOICE_FILE);
            if ((!File_isFile(f))) {
                const char * j2c_return_2 = "";
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            BufferedReader * br = BufferedReader_new(InputStreamReader_new(FileInputStream_new(f), "UTF-8"));
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            const char * l = BufferedReader_readLine(br);
            const char * j2c_return_3 = ((l == NULL) ? "" : Str_trim(l));
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                return "";
            }
        }
    }
}

/* completo: 0 TODO */
void ModLoader_saveChoice(Context * ctx, const char * id) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * f = AndroidData_getBaseFile(ctx, ModLoader_CHOICE_FILE);
            if ((File_getParentFile(f) != NULL)) {
                File_mkdirs(File_getParentFile(f));
            }
            FileOutputStream * o = FileOutputStream_new(f);
            {
                J2CExFrame j2c_tf2;
                volatile int j2c_tr2 = 0;
                static const int32_t j2c_tc2[] = { J2C_EX_Throwable };
                J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                if (setjmp(j2c_tf2.jb) == 0) {
                    OutputStream_writeArray(((OutputStream *)(o)), Str_getBytes(id));
                    J2C_ex_pop(&j2c_tf2);
                } else {
                    void *j2c_te2 = j2c_tf2.exc;
                    {
                        FileOutputStream_close(o);
                        j2c_tr2 = 1;
                        J2C_throw(j2c_te2);
                    }
                }
                if (!j2c_tr2) {
                    FileOutputStream_close(o);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                LogUtil_log(J2C_concat("ModLoader.saveChoice: ", J2C_ex_toString(t)));
            }
        }
    }
}

/* completo: 0 TODO */
void ModLoader_activate(Context * ctx, const char * id) {
    File * d = NULL;
    const char * act = "";
    if (((id != NULL) && (Str_len(id) > 0))) {
        {
        File * f = File_new2(AndroidData_getBaseFile(ctx, "Mods"), id);
        if (File_isDirectory(f)) {
            {
            (d = ModLoader_dataDir(f));
            (act = id);
            }
        }
        }
    }
    (ModLoader_active = J2C_strkeep(act));
    (ModLoader_dir = d);
    if ((d != NULL)) {
        {
        File_mkdirs(d);
        File_mkdirs(File_new2(d, "Config"));
        }
    }
    LogUtil_log(J2C_concat("ModLoader: ", ((d == NULL) ? "jogo base" : J2C_concat("mod ", act))));
    if ((d != NULL)) {
        {
        const char * * need = J2C_ARRLIT(const char *, 6, "gamedata.pac", "text00.pac", "mk.bin", "save.bin", "char00.pac", "back00.pac");
        const char * sb = J2C_concat(J2C_concat("ModLoader dados em ", File_getAbsolutePath(d)), ":");
        for (int32_t i = 0; (i < J2C_ALEN(need)); (i++)) {
            {
            File * nf = File_new2(d, need[i]);
            File * bf = AndroidData_getBaseFile(ctx, need[i]);
            (sb = J2C_concat(J2C_concat(J2C_concat(J2C_concat(sb, " "), need[i]), "="), (File_isFile(nf) ? "mod" : (File_isFile(bf) ? "base" : "AUSENTE"))));
            }
        }
        LogUtil_log(sb);
        }
    }
}

/* completo: 0 TODO */
void ModLoader_show(Context * ctx, Runnable * then) {
    (ModLoader_chosen = false);
    int32_t volatile n = 0;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (n = ModLoader_scan(ctx));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                LogUtil_log(J2C_concat("ModLoader.show: ", J2C_ex_toString(t)));
            }
        }
    }
    if ((n == 0)) {
        {
        ModLoader_activate(ctx, "");
        ModLoader_finish(then);
        return;
        }
    }
    const char * last = ModLoader_savedChoice(ctx);
    (ModLoader_dir = NULL);
    ModLoader_buildPage(ctx, last, then);
}

/* completo: 0 TODO */
void ModLoader_finish(Runnable * then) {
    (ModLoader_chosen = true);
    if ((then != NULL)) {
        j2c_virt_run_0((void *)(then));
    }
}

/* completo: 0 TODO */
void ModLoader_pick(Context * ctx, ModEntry * m, Runnable * then) {
    ModLoader_saveChoice(ctx, m->id);
    ModLoader_activate(ctx, m->id);
    ExtraModes_closeDialog();
    ModLoader_finish(then);
}

/* parcial: 2 TODO */
void ModLoader_buildPage(Context * ctx, const char * last, Runnable * then) {
    FrameLayout * root = FrameLayout_new();
    GradientDrawable * bgGrad = GradientDrawable_new();
    View_setBackground(root, bgGrad);
    Bitmap * bg = ModLoader_loadBitmap(ctx, AndroidData_getBaseFile(ctx, ModLoader_BACKGROUND), 0);
    if ((bg != NULL)) {
        {
        ImageView * iv = ImageView_new();
        ImageView_setScaleType(iv, 2);
        ImageView_setImageBitmap(iv, bg);
        ViewGroup_addView(root, iv, LayoutParams_newA(-1, -1));
        View * shade = View_new();
        View_setBackgroundColor(shade, 0x99000000);
        ViewGroup_addView(root, shade, LayoutParams_newA(-1, -1));
        }
    }
    LinearLayout * col = LinearLayout_new(ctx);
    LinearLayout_setOrientation(col, 1);
    View_setPadding(col, ExtraModes_dp(ctx, 20), ExtraModes_dp(ctx, 14), ExtraModes_dp(ctx, 20), ExtraModes_dp(ctx, 14));
    TextView * title = ExtraModes_label(ctx, ModLoader_tr("Escolha o mod", "Choose a mod"), 22, 0xFFFFD34D, true);
    ViewGroup_addView(col, title, LayoutParams_newA(ModLoader_pageWidth(ctx), -2));
    for (int32_t i = 0; (i < J2CList_size(ModLoader_mods)); (i++)) {
        {
        ModEntry * m = ((ModEntry *)(J2CList_get(ModLoader_mods, i)));
        ViewGroup_addView(col, ModLoader_row(ctx, m, Str_eq(m->id, last), ModLoader_anon2_new(ctx, m, then)), ModLoader_rowParams(ctx));
        }
    }
    ScrollView * sv = ScrollView_new(ctx);
    ViewGroup_addView(sv, col, LayoutParams_newA(-1, -2));
    ViewGroup_addView(root, sv, LayoutParams_newA(-1, -1));
    (ExtraModes_backAction = NULL);
    ExtraModes_closeDialog();
    ExtraModes_setContent(ctx, root);
}

/* parcial: 1 TODO */
int32_t ModLoader_pageWidth(Context * ctx) {
    return (ap_displayMetrics()->widthPixels - ExtraModes_dp(ctx, 40));
}

/* completo: 0 TODO */
LayoutParams * ModLoader_rowParams(Context * ctx) {
    LayoutParams * p = LayoutParams_newA(ModLoader_pageWidth(ctx), -2);
    (p->mt = ExtraModes_dp(ctx, 10));
    return p;
}

/* completo: 0 TODO */
View * ModLoader_row(Context * ctx, ModEntry * m, bool current, Runnable * action) {
    LinearLayout * r = LinearLayout_new(ctx);
    LinearLayout_setOrientation(r, 0);
    LinearLayout_setGravity(r, Gravity_CENTER_VERTICAL);
    GradientDrawable * g = GradientDrawable_new();
    GradientDrawable_setColor(g, 0xCC0B2A4A);
    GradientDrawable_setStroke(g, ExtraModes_dp(ctx, (current ? 3 : 2)), (current ? 0xFFFFD34D : 0xFF39C6FF));
    GradientDrawable_setCornerRadius(g, ExtraModes_dp(ctx, 10));
    View_setBackground(r, g);
    View_setPadding(r, ExtraModes_dp(ctx, 10), ExtraModes_dp(ctx, 8), ExtraModes_dp(ctx, 10), ExtraModes_dp(ctx, 8));
    ImageView * icon = ImageView_new();
    ImageView_setScaleType(icon, 1);
    Bitmap * b = ModLoader_loadBitmap(ctx, m->icon, ExtraModes_dp(ctx, 64));
    if ((b != NULL)) {
        ImageView_setImageBitmap(icon, b);
    }
    ViewGroup_addView(r, icon, LayoutParams_newA(ExtraModes_dp(ctx, 64), ExtraModes_dp(ctx, 64)));
    LinearLayout * text = LinearLayout_new(ctx);
    LinearLayout_setOrientation(text, 1);
    View_setPadding(text, ExtraModes_dp(ctx, 12), 0, 0, 0);
    TextView * name = ExtraModes_label(ctx, m->name, 18, 4294967295, true);
    TextView_setGravity(name, Gravity_LEFT);
    ViewGroup_addView(text, name, NULL);
    const char * sub = ((Str_len(m->author) > 0) ? J2C_concat(ModLoader_tr("por ", "by "), m->author) : "");
    if ((Str_len(sub) > 0)) {
        {
        TextView * a = ExtraModes_label(ctx, sub, 13, 0xFF9FD8FF, false);
        TextView_setGravity(a, Gravity_LEFT);
        ViewGroup_addView(text, a, NULL);
        }
    }
    if ((Str_len(m->desc) > 0)) {
        {
        TextView * d = ExtraModes_label(ctx, m->desc, 13, 0xFFDDDDDD, false);
        TextView_setGravity(d, Gravity_LEFT);
        ViewGroup_addView(text, d, NULL);
        }
    }
    ViewGroup_addView(r, text, LayoutParams_newA((ModLoader_pageWidth(ctx) - ExtraModes_dp(ctx, ((64 + 20) + 12))), -2));
    View_setOnClickListener(r, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(ModLoader_anon3_new(action)));
    return r;
}

/* parcial: 1 TODO */
Bitmap * ModLoader_loadBitmap(Context * ctx, File * f, int32_t maxPx) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (((f == NULL) || (!File_isFile(f)))) {
        return NULL;
    }
    DisplayMetrics * dm = ap_displayMetrics();
    int32_t wantW = ((maxPx > 0) ? maxPx : dm->widthPixels);
    int32_t wantH = ((maxPx > 0) ? maxPx : dm->heightPixels);
    BitmapFactory_Options * o = Options_new();
    (o->inJustDecodeBounds = true);
    BitmapFactory_decodeFile(File_getAbsolutePath(f), o);
    int32_t sample = 1;
    while ((((o->outWidth / (sample * 2)) >= wantW) && ((o->outHeight / (sample * 2)) >= wantH))) {
        (sample *= 2);
    }
    (o = Options_new());
    (o->inSampleSize = sample);
    return BitmapFactory_decodeFile(File_getAbsolutePath(f), o);
}

/* parcial: 4 TODO */
const char * ModLoader_tr(const char * pt, const char * en) {
    return (J2C_TODO("metodo de objeto sem tipo", "equals") ? pt : en);
}

void ModLoader__clinit(void) {
    ModLoader_active = "";
    ModLoader_CHOICE_FILE = "Config/ModLoader.sav";
    ModLoader_DEFAULT_ICON = "Config/ModLoader/mod_icon.png";
    ModLoader_BACKGROUND = "Config/ModLoader/bg.jpg";
    ModLoader_mods = J2CList_new();
}
