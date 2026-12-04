/* j2c v4: OnlineStore */
#include "j2c_all.h"

const char * OnlineStore_DIR;
const char * OnlineStore_DEFAULT_URL;
Handler * OnlineStore_netHandler;
Runnable * OnlineStore_netPoll;
bool OnlineStore_polling;
Runnable * OnlineStore_whenSaved;
Runnable * OnlineStore_whenFailed;
Bitmap * OnlineStore_picture;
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
void OnlineStore_showMods(void) {
    Context * ctx = Utility_activ;
    J2CList * b = J2CList_new();
    J2CList_add(b, (void *)(OnlineStore_backToStore(ctx)));
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(OnlineStore_readCatalog()); j2c_iNone++) {
        Mod * m = (Mod *)J2CList_get(OnlineStore_readCatalog(), j2c_iNone);
        {
        const char * t = m->name;
        if ((OnlineStore_installedAs(m) >= 0)) {
            (t = J2C_concat(t, ExtraModes_tr("  -  baixado", "  -  downloaded")));
        }
        J2CList_add(b, (void *)(ExtraModes_button(ctx, t, OnlineStore_anon4_new(m))));
        }
    }
    OnlineStore_page(ctx, ExtraModes_tr("Loja online", "Online store"), b);
}

/* completo: 0 TODO */
void OnlineStore_loadPicture(Mod * m) {
    OnlineStore_fetch(m->thumb, J2C_concat(OnlineStore_DIR, "thumb.tmp"), OnlineStore_anon5_new(m), OnlineStore_anon6_new());
}

/* completo: 0 TODO */
void OnlineStore_showMod(Mod * m, bool withPicture) {
    Context * ctx = Utility_activ;
    J2CList * b = J2CList_new();
    if ((Str_len(m->description) > 0)) {
        J2CList_add(b, (void *)(ExtraModes_label(ctx, m->description, 15, 4294967295, false)));
    }
    J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_tr("Baixar", "Download"), OnlineStore_anon7_new(m))));
    J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_tr("Voltar", "Back"), OnlineStore_anon8_new())));
    if (withPicture) {
        {
        Bitmap * old = OnlineStore_picture;
        (OnlineStore_picture = ExtraModes_loadBitmap(J2C_concat(OnlineStore_DIR, "thumb.tmp")));
        (ExtraModes_menuPicture = OnlineStore_picture);
        OnlineStore_page(ctx, m->name, b);
        if ((old != NULL)) {
            Bitmap_recycle(old);
        }
        }
    } else {
        {
        OnlineStore_page(ctx, m->name, b);
        }
    }
    (ExtraModes_backAction = OnlineStore_anon9_new());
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
            File_delete(out);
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
    Utility_saveOnlineChar(target, OnlineStore_saleText(m), m->price);
    touhouflowerstap_ensureTotalChars((target + 1));
    OnlineStore_message(J2C_concat(m->name, ExtraModes_tr(": baixado. Desbloqueie na loja.", ": downloaded. Unlock it in the store.")));
}

/* completo: 0 TODO */
void OnlineStore_message(const char * text) {
    Context * ctx = Utility_activ;
    J2CList * b = J2CList_new();
    J2CList_add(b, (void *)(ExtraModes_label(ctx, text, 15, 4294967295, false)));
    J2CList_add(b, (void *)(OnlineStore_backToStore(ctx)));
    OnlineStore_page(ctx, ExtraModes_tr("Loja online", "Online store"), b);
}

/* completo: 0 TODO */
TextView * OnlineStore_backToStore(Context * ctx) {
    return ExtraModes_button(ctx, ExtraModes_tr("Voltar", "Back"), OnlineStore_anon12_new());
}

/* completo: 0 TODO */
void OnlineStore_leaveOnline(void) {
    NetFile_netCancel();
    PortMenu_store();
}

/* completo: 0 TODO */
void OnlineStore_page(Context * ctx, const char * title, J2CList * b) {
    PortMenu_showMenu(ctx, title, b);
    (ExtraModes_backAction = OnlineStore_anon13_new());
}

void OnlineStore__clinit(void) {
    OnlineStore_DIR = "Store/Online/";
    OnlineStore_DEFAULT_URL = "https://github.com/GdGohan/TapUtilPlus/raw/refs/heads/main/CHARS/OnlineStoreExample.ini";
}

