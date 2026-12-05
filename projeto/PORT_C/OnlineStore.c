/* j2c v4: OnlineStore */
#include "j2c_all.h"
/* HorizontalScrollView(ctx): o tradutor criou um View comum */
#define View_new() ScrollView_new(true)

const char * OnlineStore_DIR;
const char * OnlineStore_DEFAULT_URL;
Handler * OnlineStore_netHandler;
Runnable * OnlineStore_netPoll;
bool OnlineStore_polling;
Runnable * OnlineStore_whenSaved;
Runnable * OnlineStore_whenFailed;
J2CList * OnlineStore_pictureUrls;
J2CList * OnlineStore_pictureViews;
J2CList * OnlineStore_gotPictures;
int32_t OnlineStore_pictureSize;
Runnable * OnlineStore_exitPage;
void OnlineStore___init(OnlineStore *self) {
    if (!self) return;
}

OnlineStore *OnlineStore_new(void) {
    OnlineStore *self = (OnlineStore *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore));
    if (!self) return NULL;
    self->__cls = OnlineStore_CLSID;
    OnlineStore___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_fetch(const char * url, const char * path, Runnable * saved, Runnable * failed) {
    const char * src = url;
    if ((!Str_startsWith(url, "http"))) {
        (src = (((Str_len(url) == 0) || Str_contains(url, "..")) ? "" : File_getAbsolutePath(Utility_getFile(J2C_concat(OnlineStore_DIR, url)))));
    }
    Utility_getFolder("Store/Online");
    (OnlineStore_whenSaved = saved);
    (OnlineStore_whenFailed = failed);
    NetFile_netBegin(src, File_getAbsolutePath(Utility_getFile(path)));
    if (OnlineStore_polling) {
        return;
    }
    (OnlineStore_polling = true);
    if ((OnlineStore_netHandler == NULL)) {
        {
        (OnlineStore_netHandler = Handler_new(Looper_getMainLooper()));
        (OnlineStore_netPoll = OnlineStore_anon1_new());
        }
    }
    Handler_postDelayed(OnlineStore_netHandler, (Runnable)j2c_tramp_Runnable_run_0, OnlineStore_netPoll, (int64_t)(50));
}

/* completo: 0 TODO */
void OnlineStore_pollNet(void) {
    int32_t st = NetFile_netState();
    if ((st == 0)) {
        {
        Handler_postDelayed(OnlineStore_netHandler, (Runnable)j2c_tramp_Runnable_run_0, OnlineStore_netPoll, (int64_t)(50));
        return;
        }
    }
    (OnlineStore_polling = false);
    if ((st == 1)) {
        j2c_virt_run_0((void *)(OnlineStore_whenSaved));
    } else if ((st == (-1))) {
        j2c_virt_run_0((void *)(OnlineStore_whenFailed));
    }
}

/* completo: 0 TODO */
const char * OnlineStore_catalogUrl(void) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ExtraModes_readLines("Store/link.txt")); j2c_iNone++) {
        const char * l = (const char *)J2CList_get(ExtraModes_readLines("Store/link.txt"), j2c_iNone);
        {
        const char * v = Str_trim(l);
        if (Str_startsWith(v, "http")) {
            return v;
        }
        }
    }
    if ((Utility_DebugMode2() && File_exists(Utility_getFile(J2C_concat(OnlineStore_DIR, "OnlineStoreExample.ini"))))) {
        return "OnlineStoreExample.ini";
    }
    return OnlineStore_DEFAULT_URL;
}

/* completo: 0 TODO */
void OnlineStore_showCatalog(void) {
    OnlineStore_message(ExtraModes_tr("Carregando...", "Loading..."));
    OnlineStore_fetch(OnlineStore_catalogUrl(), J2C_concat(OnlineStore_DIR, "catalog.tmp"), OnlineStore_anon2_new(), OnlineStore_anon3_new());
}

/* completo: 0 TODO */
J2CList * OnlineStore_readCatalog(void) {
    J2CList * out = J2CList_new();
    Mod * m = NULL;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ExtraModes_readLines(J2C_concat(OnlineStore_DIR, "catalog.tmp"))); j2c_iNone++) {
        const char * l = (const char *)J2CList_get(ExtraModes_readLines(J2C_concat(OnlineStore_DIR, "catalog.tmp")), j2c_iNone);
        {
        const char * s = Str_trim(l);
        if (((((Str_len(s) == 0) || Str_startsWith(s, "//")) || Str_startsWith(s, ";")) || Str_startsWith(s, "#"))) {
            continue;
        }
        if ((Str_startsWith(s, "[") && Str_endsWith(s, "]"))) {
            {
            Header * h = OnlineStoreIds_parseHeader(Str_sub2(s, 1, (Str_len(s) - 1)));
            (m = NULL);
            if (((h == NULL) || (h->number > 99))) {
                continue;
            }
            (m = Mod_new());
            (m->id = h->number);
            (m->replace = h->replace);
            J2CList_add(out, (void *)(m));
            continue;
            }
        }
        int32_t eq = Str_indexOfC(s, '=');
        if (((m == NULL) || (eq <= 0))) {
            continue;
        }
        const char * k = Str_trim(Str_sub2(s, 0, eq));
        const char * v = Str_trim(Str_sub(s, (eq + 1)));
        if (Str_eq(k, "name")) {
            (m->name = J2C_strkeep(v));
        } else if (Str_eq(k, "description")) {
            (m->description = J2C_strkeep(v));
        } else if (Str_eq(k, "price")) {
            (m->price = J2C_strkeep(v));
        } else if (Str_eq(k, "thumb")) {
            (m->thumb = J2C_strkeep(v));
        } else if (Str_eq(k, "img1")) {
            (m->img1 = J2C_strkeep(v));
        } else if (Str_eq(k, "img2")) {
            (m->img2 = J2C_strkeep(v));
        } else if (Str_eq(k, "img3")) {
            (m->img3 = J2C_strkeep(v));
        } else if (Str_eq(k, "x")) {
            (m->cropX = ExtraModes_toInt(v, m->cropX));
        } else if (Str_eq(k, "y")) {
            (m->cropY = ExtraModes_toInt(v, m->cropY));
        } else if (Str_eq(k, "size")) {
            (m->cropSize = ExtraModes_toInt(v, m->cropSize));
        } else if (Str_eq(k, "pac1")) {
            (m->pac1 = J2C_strkeep(v));
        } else if (Str_eq(k, "pac2")) {
            (m->pac2 = J2C_strkeep(v));
        } else if (Str_eq(k, "pac3")) {
            (m->pac3 = J2C_strkeep(v));
        }
        }
    }
    return out;
}

/* completo: 0 TODO */
void OnlineStore_addPicture(Context * ctx, LinearLayout * to, const char * url, int32_t size) {
    ImageView * iv = ImageView_new();
    ImageView_setScaleType(iv, 1);
    (OnlineStore_pictureSize = ExtraModes_dp(ctx, size));
    J2CList_add(OnlineStore_pictureUrls, (void *)(J2C_strkeep(url)));
    J2CList_add(OnlineStore_pictureViews, (void *)(iv));
    ViewGroup_addView(to, iv, PortMenu_box(ctx, size, size, 8, 8));
}

/* completo: 0 TODO */
const char * OnlineStore_pictureFile(int32_t n) {
    return J2C_concat(J2C_concat(J2C_concat(OnlineStore_DIR, "pic"), Str_valueOfI((int32_t)(n))), ".tmp");
}

/* completo: 0 TODO */
void OnlineStore_loadPicture(int32_t i, int32_t page) {
    if (((page != PortMenu_pageId) || (i >= J2CList_size(OnlineStore_pictureUrls)))) {
        return;
    }
    const char * url = ((const char *)(J2CList_get(OnlineStore_pictureUrls, i)));
    int32_t got = J2CList_indexOfK(OnlineStore_gotPictures, ((const void *)(url)), J2C_K_STR);
    if ((got >= 0)) {
        {
        OnlineStore_showPicture(i, got);
        OnlineStore_loadPicture((i + 1), page);
        return;
        }
    }
    if ((Str_len(url) == 0)) {
        {
        OnlineStore_loadPicture((i + 1), page);
        return;
        }
    }
    OnlineStore_fetch(url, OnlineStore_pictureFile(J2CList_size(OnlineStore_gotPictures)), OnlineStore_anon4_new(i, page, url), OnlineStore_anon5_new(i, page));
}

/* completo: 0 TODO */
void OnlineStore_showPicture(int32_t i, int32_t file) {
    Bitmap * b = ExtraModes_loadBitmap(OnlineStore_pictureFile(file));
    if ((b == NULL)) {
        return;
    }
    int32_t big = J2C_maxI(Bitmap_getWidth(b), Bitmap_getHeight(b));
    if ((big > OnlineStore_pictureSize)) {
        {
        Bitmap * small = Bitmap_createScaledBitmap(b, J2C_maxI(1, ((Bitmap_getWidth(b) * OnlineStore_pictureSize) / big)), J2C_maxI(1, ((Bitmap_getHeight(b) * OnlineStore_pictureSize) / big)), true);
        Bitmap_recycle(b);
        (b = small);
        }
    }
    ImageView_setImageBitmap(((ImageView *)(J2CList_get(OnlineStore_pictureViews, i))), PortMenu_keep(b));
}

/* completo: 0 TODO */
void OnlineStore_showMods(void) {
    Context * ctx = Utility_activ;
    J2CList * old = OnlineStore_startPage();
    LinearLayout * root = OnlineStore_shopPage(ctx);
    LinearLayout * cards = PortMenu_linear(ctx, false);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(OnlineStore_readCatalog()); j2c_iNone++) {
        Mod * m = (Mod *)J2CList_get(OnlineStore_readCatalog(), j2c_iNone);
        {
        LinearLayout * card = PortMenu_linear(ctx, true);
        View_setPadding(card, 0, ExtraModes_dp(ctx, 8), 0, 0);
        OnlineStore_addPicture(ctx, card, m->thumb, 150);
        ViewGroup_addView(card, ExtraModes_label(ctx, J2C_concat(m->name, ((OnlineStore_installedAs(m) >= 0) ? " *" : "")), 14, 4294967295, false), PortMenu_box(ctx, 150, PortMenu_WRAP, 8, 8));
        FrameLayout * f = PortMenu_windowBox(ctx, 0, card, 200);
        View_setOnClickListener(f, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(OnlineStore_anon6_new(m)));
        ViewGroup_addView(cards, f, PortMenu_box(ctx, 166, 200, 0, 0));
        }
    }
    HorizontalScrollView * hsv = View_new();
    ViewGroup_addView(hsv, cards, LayoutParams_newA(PortMenu_WRAP, PortMenu_WRAP));
    ViewGroup_addView(root, hsv, LayoutParams_newW(PortMenu_FILL, 0, 1.0f));
    OnlineStore_showShop(ctx, root, old, false);
}

/* completo: 0 TODO */
void OnlineStore_showMod(Mod * m) {
    Context * ctx = Utility_activ;
    J2CList * old = OnlineStore_startPage();
    LinearLayout * root = OnlineStore_shopPage(ctx);
    LinearLayout * slide = PortMenu_linear(ctx, false);
    OnlineStore_addPicture(ctx, slide, m->img1, 170);
    OnlineStore_addPicture(ctx, slide, m->img2, 170);
    OnlineStore_addPicture(ctx, slide, m->img3, 170);
    HorizontalScrollView * hsv = View_new();
    ViewGroup_addView(hsv, slide, LayoutParams_newA(PortMenu_WRAP, PortMenu_WRAP));
    ViewGroup_addView(root, hsv, LayoutParams_newW(PortMenu_FILL, 0, 1.0f));
    const char * text = ((Str_len(m->description) > 0) ? J2C_concat(J2C_concat(m->name, " - "), m->description) : m->name);
    ViewGroup_addView(root, ExtraModes_label(ctx, text, 13, 4294967295, false), PortMenu_box(ctx, PortMenu_FILL, PortMenu_WRAP, 8, 8));
    ViewGroup_addView(root, PortMenu_plainButton(ctx, "Download", OnlineStore_anon7_new(m)), PortMenu_box(ctx, PortMenu_FILL, 36, 8, 8));
    OnlineStore_showShop(ctx, root, old, true);
}

/* completo: 0 TODO */
J2CList * OnlineStore_startPage(void) {
    (OnlineStore_pictureUrls = J2CList_new());
    (OnlineStore_pictureViews = J2CList_new());
    return PortMenu_newPage();
}

/* completo: 0 TODO */
LinearLayout * OnlineStore_shopPage(Context * ctx) {
    LinearLayout * root = PortMenu_linear(ctx, true);
    PortMenu_picture(ctx, root, "Store/ui_back.png", 0xFF0B2A4A);
    LinearLayout * bar = PortMenu_shopBar(ctx);
    PortMenu_addBarButton(ctx, bar, "Exit", 110, OnlineStore_anon8_new());
    ViewGroup_addView(root, bar, PortMenu_box(ctx, PortMenu_FILL, 42, 0, 0));
    return root;
}

/* completo: 0 TODO */
void OnlineStore_showShop(Context * ctx, View * root, J2CList * old, bool toList) {
    (OnlineStore_exitPage = OnlineStore_anon9_new(toList));
    PortMenu_showPage(ctx, root, old, OnlineStore_exitPage);
    OnlineStore_loadPicture(0, PortMenu_pageId);
}

/* completo: 0 TODO */
const char * OnlineStore_saleText(Mod * m) {
    return J2C_concat(J2C_concat(m->name, "|"), m->description);
}

/* completo: 0 TODO */
bool OnlineStore_anyFile(int32_t id) {
    const char * nn = Utility_InttoString(2, id);
    Context * ctx = Utility_activ;
    return ((Utility_checkFile(ctx, J2C_concat(J2C_concat("char", nn), ".pac")) || Utility_checkFile(ctx, J2C_concat(J2C_concat("chardemo", nn), ".pac"))) || Utility_checkFile(ctx, J2C_concat(J2C_concat("charf00", nn), ".pac")));
}

/* completo: 0 TODO */
int32_t OnlineStore_installedAs(Mod * m) {
    if (m->replace) {
        return (-1);
    }
    J2CList * text = ExtraModes_readLines("Store/CharDescription.txt");
    for (int32_t i = 0; (i < J2CList_size(text)); (i++)) {
        {
        if ((Str_eq(Str_trim(((const char *)(J2CList_get(text, i)))), Str_trim(OnlineStore_saleText(m))) && File_exists(Utility_getFile(J2C_concat(J2C_concat("chardemo", Utility_InttoString(2, i)), ".pac"))))) {
            return i;
        }
        }
    }
    return (-1);
}

/* completo: 0 TODO */
int32_t OnlineStore_installTarget(Mod * m) {
    if (m->replace) {
        return m->id;
    }
    int32_t same = OnlineStore_installedAs(m);
    if ((same >= 0)) {
        return same;
    }
    int32_t next = 0;
    for (int32_t i = 0; (i < 100); (i++)) {
        if (OnlineStore_anyFile(i)) {
            (next = (i + 1));
        }
    }
    return next;
}

/* completo: 0 TODO */
const char * OnlineStore_pac(Mod * m, int32_t part) {
    return ((part == 1) ? m->pac1 : ((part == 2) ? m->pac2 : m->pac3));
}

/* completo: 0 TODO */
void OnlineStore_install(Mod * m, int32_t target, int32_t part) {
    if ((target > 99)) {
        {
        OnlineStore_message(ExtraModes_tr("Não há mais espaço para personagens.", "No free character slot."));
        return;
        }
    }
    if ((part > 3)) {
        {
        OnlineStore_finishInstall(m, target);
        return;
        }
    }
    OnlineStore_message(J2C_concat(J2C_concat(ExtraModes_tr("Baixando ", "Downloading "), Str_valueOfI((int32_t)(part))), "/3..."));
    OnlineStore_fetch(OnlineStore_pac(m, part), J2C_concat(J2C_concat(J2C_concat(OnlineStore_DIR, "part"), Str_valueOfI((int32_t)(part))), ".tmp"), OnlineStore_anon10_new(m, part, target), OnlineStore_anon11_new());
}

/* completo: 0 TODO */
void OnlineStore_finishInstall(Mod * m, int32_t target) {
    bool ok = true;
    for (int32_t part = 1; (part <= 3); (part++)) {
        {
        File * out = Utility_getFile(OnlineStoreIds_nomeLocal(OnlineStore_pac(m, part), part, target));
        if (File_exists(out)) {
            {
            File * keep = File_new2(Utility_getFolder(J2C_concat(OnlineStore_DIR, "original")), File_getName(out));
            if (File_exists(keep)) {
                File_delete(out);
            } else {
                File_renameTo(out, keep);
            }
            }
        }
        if ((!File_renameTo(Utility_getFile(J2C_concat(J2C_concat(J2C_concat(OnlineStore_DIR, "part"), Str_valueOfI((int32_t)(part))), ".tmp")), out))) {
            (ok = false);
        }
        }
    }
    if ((!ok)) {
        {
        OnlineStore_message(ExtraModes_tr("Não foi possível gravar os arquivos.", "Could not write the files."));
        return;
        }
    }
    int32_t got = J2CList_indexOfK(OnlineStore_gotPictures, ((const void *)(m->thumb)), J2C_K_STR);
    if ((got >= 0)) {
        {
        NetFile_saveIcon(File_getAbsolutePath(Utility_getFile(OnlineStore_pictureFile(got))), File_getAbsolutePath(Utility_getFile(J2C_concat(J2C_concat("Store/char", Utility_InttoString(2, target)), ".png"))), m->cropX, m->cropY, m->cropSize);
        }
    }
    Utility_saveOnlineChar(target, OnlineStore_saleText(m), m->price);
    touhouflowerstap_ensureTotalChars((target + 1));
    OnlineStore_message(J2C_concat(m->name, ExtraModes_tr(": baixado. Desbloqueie na loja.", ": downloaded. Unlock it in the store.")));
}

/* completo: 0 TODO */
void OnlineStore_message(const char * text) {
    Context * ctx = Utility_activ;
    J2CList * old = OnlineStore_startPage();
    LinearLayout * root = OnlineStore_shopPage(ctx);
    TextView * t = ExtraModes_label(ctx, text, 16, 4294967295, false);
    ViewGroup_addView(root, t, LayoutParams_newW(PortMenu_FILL, 0, 1.0f));
    OnlineStore_showShop(ctx, root, old, false);
}

void OnlineStore__clinit(void) {
    OnlineStore_DIR = "Store/Online/";
    OnlineStore_DEFAULT_URL = "https://github.com/GdGohan/TapUtilPlus/raw/refs/heads/main/CHARS/OnlineStoreExample.ini";
    OnlineStore_pictureUrls = J2CList_new();
    OnlineStore_pictureViews = J2CList_new();
    OnlineStore_gotPictures = J2CList_new();
}

