/* j2c v4: ExtraModes */
#include "j2c_all.h"
#include <errno.h>
#include <time.h>
/* java.util.Random minimo (xorshift32): nextInt(bound) e nextBoolean; semeado pelo relogio. */
static uint32_t ExtraModes_rndState = 2463534242u;
/* android.widget.ScrollView(ctx): no C ScrollView_new recebe "horizontal"; o tradutor passou o ctx (verdadeiro = rolagem horizontal, o menu saia amassado). */
#define ScrollView_new(ctx_) ScrollView_new(false)

static bool ExtraModes_hasUI(void);
static bool ExtraModes_rndBool(void);
static int32_t ExtraModes_rndInt(int32_t bound);
static uint32_t ExtraModes_rndRaw(void);
static void ExtraModes_shuffleList(J2CList * l);

/* Os dialogos dos modos extras (menu de modos, Tournament, Mission 100, Events, tamanho de equipe) sao Dialog/View do Android;
 * o port os desenha com a camada de UI (ui_root.c / UiOverlay). O jogo espera a escolha num laco Thread.sleep: Thread_sleep bombeia a UI
 * (ap_sleep_hook). No navegador (Emscripten, sem thread nem ASYNCIFY) esse laco travaria a aba: la segue sem UI (modo Arcade). */
/* Os dialogos dos modos extras (menu de modos, Tournament, Mission 100, Events, tamanho de equipe) sao Dialog/View do Android;
 * o port os desenha com a camada de UI (ui_root.c / UiOverlay). O jogo espera a escolha num laco Thread.sleep: Thread_sleep bombeia a UI
 * (ap_sleep_hook). No navegador (Emscripten, sem thread nem ASYNCIFY) esse laco travaria a aba: la segue sem UI (modo Arcade). */
static bool ExtraModes_hasUI(void) {
#ifdef __EMSCRIPTEN__
    return false;
#else
    return true;
#endif
}

static bool ExtraModes_rndBool(void) {
    return (ExtraModes_rndRaw() >> 16) & 1;
}

static int32_t ExtraModes_rndInt(int32_t bound) {
    return bound > 0 ? (int32_t)(ExtraModes_rndRaw() % (uint32_t)bound) : 0;
}

static uint32_t ExtraModes_rndRaw(void) {
    uint32_t x = ExtraModes_rndState;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    return (ExtraModes_rndState = x);
}

static void ExtraModes_shuffleList(J2CList * l) {
    for (int32_t i = J2CList_size(l); i > 1; i--) {
        int32_t j = ExtraModes_rndInt(i);
        void *t = J2CList_get(l, i - 1);
        J2CList_set(l, i - 1, J2CList_get(l, j));
        J2CList_set(l, j, t);
    }
}


int32_t ExtraModes_NONE;
int32_t ExtraModes_TOURNAMENT;
int32_t ExtraModes_MISSION100;
int32_t ExtraModes_EVENT;
bool ExtraModes_pauseGame;
bool ExtraModes_cancelled;
int32_t ExtraModes_mode;
int32_t ExtraModes_fights;
int32_t ExtraModes_forcedPlayer;
bool ExtraModes_started;
int32_t * ExtraModes_opponents;
int32_t * ExtraModes_backs;
int32_t ExtraModes_playerChar;
int32_t ExtraModes_difficulty;
bool ExtraModes_cleared;
Event * ExtraModes_currentEvent;
int32_t ExtraModes_tRounds;
int32_t ExtraModes_tSize;
int32_t ExtraModes_playerSlot;
int32_t * ExtraModes_slots;
int32_t * * ExtraModes_aiWin;
bool ExtraModes_cfgLoaded;
bool ExtraModes_cfgUse;
int32_t * ExtraModes_cfgTournamentSize;
int32_t ExtraModes_cfgMissionFights;
bool ExtraModes_cfgIntroShown;
Random * ExtraModes_rnd;
Dialog * ExtraModes_dialog;
MediaPlayer * ExtraModes_introPlayer;
Runnable * ExtraModes_backAction;
Bitmap * ExtraModes_menuPicture;
J2CList * ExtraModes_slides;
int32_t ExtraModes_slideIdx;
Runnable * ExtraModes_slideTimer;
Handler * ExtraModes_uiHandler;
const char * ExtraModes_introCharacter;
const char * ExtraModes_introName;
const char * ExtraModes_introSide;
void ExtraModes___init(ExtraModes *self) {
    if (!self) return;
}

ExtraModes *ExtraModes_new(void) {
    ExtraModes *self = (ExtraModes *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes));
    if (!self) return NULL;
    self->__cls = ExtraModes_CLSID;
    ExtraModes___init(self);
    return self;
}

/* parcial: 4 TODO */
const char * ExtraModes_tr(const char * pt, const char * en) {
    return (J2C_TODO("metodo de objeto sem tipo", "equals") ? pt : en);
}

/* completo: 0 TODO */
J2CList * ExtraModes_readLines(const char * path) {
    J2CList * out = J2CList_new();
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * f = Utility_getFile(path);
            if ((!File_exists(f))) {
                J2CList * j2c_return_2 = out;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(f));
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            const char * volatile l = NULL;
            while (((l = BufferedReader_readLine(br)) != NULL)) {
                J2CList_add(out, (void *)(J2C_strkeep(l)));
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
    return out;
}

/* completo: 0 TODO */
void ExtraModes_writeText(const char * path, const char * text) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * f = Utility_getFile(path);
    if ((File_getParentFile(f) != NULL)) {
        File_mkdirs(File_getParentFile(f));
    }
    BufferedWriter * bw = BufferedWriter_newFileWriter(FileWriter_newAppend(f, false));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    BufferedWriter_write(bw, text);
    BufferedWriter_close(bw);
}

/* Integer.parseInt(v.trim().replaceAll("\\s+", "")) com catch -> def. Antes strtol recebia NULL (travava ao abrir a selecao de personagem). */
/* Integer.parseInt(v.trim().replaceAll("\\s+", "")) com catch -> def. Antes strtol recebia NULL (travava ao abrir a selecao de personagem). */
/* Integer.parseInt(v.trim().replaceAll("\\s+", "")) com catch -> def. Antes strtol recebia NULL (travava ao abrir a selecao de personagem). */
int32_t ExtraModes_toInt(const char * v, int32_t def) {
    if (v == NULL) {
        return def;
    }
    char buf[32];
    size_t n = 0;
    for (const char *p = v; *p; p++) {
        if (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == '\f' || *p == '\v') {
            continue;
        }
        if (n + 1 >= sizeof buf) {
            return def;
        }
        buf[n++] = *p;
    }
    buf[n] = 0;
    size_t i = (n > 0 && (buf[0] == '-' || buf[0] == '+')) ? 1 : 0;
    if (i >= n) {
        return def;
    }
    for (size_t k = i; k < n; k++) {
        if (buf[k] < '0' || buf[k] > '9') {
            return def;
        }
    }
    errno = 0;
    long r = strtol(buf, NULL, 10);
    if (errno == ERANGE || r < INT32_MIN || r > INT32_MAX) {
        return def;
    }
    return (int32_t)r;
}

/* completo: 0 TODO */
bool ExtraModes_isComment(const char * l) {
    return ((((Str_len(l) == 0) || Str_startsWith(l, ";")) || Str_startsWith(l, "//")) || Str_startsWith(l, "#"));
}

void ExtraModes_loadConfig(void) {
    if (ExtraModes_cfgLoaded) {
        return;
    }
    (ExtraModes_cfgLoaded = true);
    File * f = Utility_getFile("Config/Modes.ini");
    if ((!File_exists(f))) {
        {
        ExtraModes_writeText("Config/Modes.ini", J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("// Modos extras (Tournament / Mission 100 / Events)\n", "UseModes=true\n"), "// Quantidade de lutadores na chave do torneio por dificuldade (potência de 2: 2,4,8,16,32)\n"), "TournamentEasy=4\n"), "TournamentNormal=8\n"), "TournamentHard=16\n"), "// Número de lutas do Mission 100\n"), "Mission100Fights=100\n"));
        }
    }
    J2CList * j2c_lines = ExtraModes_readLines("Config/Modes.ini");
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(j2c_lines); j2c_iNone++) {
        const char * raw = (const char *)J2CList_get(j2c_lines, j2c_iNone);
        {
        const char * l = Str_trim(raw);
        if ((ExtraModes_isComment(l) || (Str_indexOfC(l, '=') < 0))) {
            continue;
        }
        const char * k = Str_trim(Str_sub2(l, 0, Str_indexOfC(l, '=')));
        const char * v = Str_trim(Str_sub(l, (Str_indexOfC(l, '=') + 1)));
        if (Str_eqIC(k, "UseModes")) {
            (ExtraModes_cfgUse = Str_eqIC(v, "true"));
        } else if (Str_eqIC(k, "TournamentEasy")) {
            (ExtraModes_cfgTournamentSize[0] = ExtraModes_toInt(v, 4));
        } else if (Str_eqIC(k, "TournamentNormal")) {
            (ExtraModes_cfgTournamentSize[1] = ExtraModes_toInt(v, 8));
        } else if (Str_eqIC(k, "TournamentHard")) {
            (ExtraModes_cfgTournamentSize[2] = ExtraModes_toInt(v, 16));
        } else if (Str_eqIC(k, "Mission100Fights")) {
            (ExtraModes_cfgMissionFights = fmax(1, fmin(999, ExtraModes_toInt(v, 100))));
        }
        }
    }
}

/* completo: 0 TODO */
bool ExtraModes_enabled(void) {
    ExtraModes_loadConfig();
    return ExtraModes_cfgUse;
}

/* completo: 0 TODO */
void ExtraModes_reset(void) {
    (ExtraModes_mode = ExtraModes_NONE);
    (ExtraModes_fights = 0);
    (ExtraModes_opponents = J2C_NEWARR(int32_t, 0));
    (ExtraModes_backs = NULL);
    (ExtraModes_forcedPlayer = (-1));
    (ExtraModes_started = false);
    (ExtraModes_cleared = false);
    (ExtraModes_currentEvent = NULL);
    (ExtraModes_playerChar = (-1));
    (ExtraModes_slots = NULL);
    (ExtraModes_aiWin = NULL);
}

/* completo: 0 TODO */
void ExtraModes_ui(Runnable * r) {
    Handler_post(Handler_new(Looper_getMainLooper()), (Runnable)j2c_tramp_Runnable_run_0, r);
}

int32_t ExtraModes_dp(Context * c, float v) {
    (void)c;
    return (int32_t)(v * ap_displayMetrics()->density + 0.5f);
}

/* completo: 0 TODO */
void ExtraModes_closeDialog(void) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (((ExtraModes_dialog != NULL) && Dialog_isShowing(ExtraModes_dialog))) {
        Dialog_dismiss(ExtraModes_dialog);
    }
    (ExtraModes_dialog = NULL);
}

/* completo: 0 TODO */
void ExtraModes_done(void) {
    ExtraModes_closeDialog();
    (ExtraModes_pauseGame = false);
}

/* completo: 0 TODO */
void ExtraModes_cancel(void) {
    (ExtraModes_cancelled = true);
    ExtraModes_done();
}

/* parcial: 1 TODO */
Dialog * ExtraModes_newDialog(Context * ctx) {
    Dialog * d = Dialog_newTheme(ctx, 0);
    Window_addFlags(Dialog_getWindow(d), 1024);   /* Theme_Black_NoTitleBar_Fullscreen: ocupa a tela toda */
    Dialog_setCancelable(d, false);
    Dialog_setOnKeyListener(d, (OnDialogKeyCb)j2c_tramp_OnDialogKeyCb_onKey_3, (void *)(ExtraModes_anon1_new()));
    return d;
}

/* completo: 0 TODO */
void ExtraModes_onBack(void) {
    if ((ExtraModes_backAction != NULL)) {
        j2c_virt_run_0((void *)(ExtraModes_backAction));
    } else {
        ExtraModes_cancel();
    }
}

/* parcial: 1 TODO */
Bitmap * ExtraModes_loadBitmap(const char * path) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * f = Utility_getFile(path);
    if ((!File_exists(f))) {
        return NULL;
    }
    DisplayMetrics * dm = ap_displayMetrics();
    BitmapFactory_Options * o = Options_new();
    (o->inJustDecodeBounds = true);
    BitmapFactory_decodeFile(File_getAbsolutePath(f), o);
    int32_t sample = 1;
    while ((((o->outWidth / (sample * 2)) >= dm->widthPixels) && ((o->outHeight / (sample * 2)) >= dm->heightPixels))) {
        (sample *= 2);
    }
    (o = Options_new());
    (o->inSampleSize = sample);
    return BitmapFactory_decodeFile(File_getAbsolutePath(f), o);
}

/* parcial: 2 TODO */
FrameLayout * ExtraModes_newRoot__0(Context * ctx, const char * bgPath) {
    FrameLayout * root = FrameLayout_new();
    GradientDrawable * bg = GradientDrawable_new();
    { static const ColorInt cols[2] = { 0xFF06182B, 0xFF020812 }; GradientDrawable_setColors(bg, GradientDrawable_TOP_BOTTOM, cols, 2); }   /* degrade azul (o tradutor perdeu o int[]) */
    View_setBackground(root, bg);
    Bitmap * b = ((bgPath == NULL) ? NULL : ExtraModes_loadBitmap(bgPath));
    if ((b != NULL)) {
        {
        ImageView * iv = ImageView_new();
        ImageView_setScaleType(iv, 2);
        ImageView_setImageBitmap(iv, b);
        ViewGroup_addView(root, iv, LayoutParams_newA(-1, -1));
        }
    }
    return root;
}

/* completo: 0 TODO */
FrameLayout * ExtraModes_newRoot__1(Context * ctx) {
    return ExtraModes_newRoot__0(ctx, NULL);
}

/* parcial: 1 TODO */
TextView * ExtraModes_label(Context * ctx, const char * t, float sp, int32_t color, bool bold) {
    TextView * tv = TextView_new(ctx);
    TextView_setText(tv, t);
    TextView_setTextSize(tv, sp);
    TextView_setTextColor(tv, color);
    TextView_setGravity(tv, Gravity_CENTER);
    if (bold) {
        TextView_setTypeface(tv, Typeface_DEFAULT_BOLD);
    }
    return tv;
}

/* completo: 0 TODO */
TextView * ExtraModes_button(Context * ctx, const char * t, Runnable * action) {
    TextView * b = ExtraModes_label(ctx, t, 17, 4294967295, true);
    GradientDrawable * g = GradientDrawable_new();
    GradientDrawable_setColor(g, 0xFF0B2A4A);
    GradientDrawable_setStroke(g, ExtraModes_dp(ctx, 2), 0xFF39C6FF);
    GradientDrawable_setCornerRadius(g, ExtraModes_dp(ctx, 10));
    View_setBackground(b, g);
    View_setPadding(b, ExtraModes_dp(ctx, 16), ExtraModes_dp(ctx, 10), ExtraModes_dp(ctx, 16), ExtraModes_dp(ctx, 10));
    View_setOnClickListener(b, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(ExtraModes_anon2_new(action)));
    return b;
}

/* completo: 0 TODO */
LayoutParams * ExtraModes_lp(Context * ctx, int32_t wDp, int32_t topDp) {
    LayoutParams * p = LayoutParams_newA(((wDp <= 0) ? -1 : ExtraModes_dp(ctx, wDp)), -2);
    (p->mt = ExtraModes_dp(ctx, topDp));
    (p->gravity = Gravity_CENTER_HORIZONTAL);
    return p;
}

/* completo: 0 TODO */
void ExtraModes_setContent(Context * ctx, View * content) {
    if ((ExtraModes_dialog == NULL)) {
        {
        (ExtraModes_dialog = ExtraModes_newDialog(ctx));
        Dialog_show(ExtraModes_dialog);
        }
    }
    Dialog_setContentView(ExtraModes_dialog, content);
}

/* completo: 0 TODO */
View * ExtraModes_menuLayout(Context * ctx, const char * title, J2CList * buttons) {
    FrameLayout * root = ExtraModes_newRoot__0(ctx, "Config/Modes/bg.png");
    ScrollView * sv = ScrollView_new(ctx);
    LinearLayout * col = LinearLayout_new(ctx);
    LinearLayout_setOrientation(col, 1);
    LinearLayout_setGravity(col, Gravity_CENTER_HORIZONTAL);
    View_setPadding(col, ExtraModes_dp(ctx, 24), ExtraModes_dp(ctx, 20), ExtraModes_dp(ctx, 24), ExtraModes_dp(ctx, 20));
    ViewGroup_addView(col, ExtraModes_label(ctx, title, 24, 0xFFFFD34D, true), ExtraModes_lp(ctx, 0, 0));
    if ((ExtraModes_menuPicture != NULL)) {
        {
        ImageView * iv = ImageView_new();
        ImageView_setScaleType(iv, 1);
        ImageView_setImageBitmap(iv, ExtraModes_menuPicture);
        LayoutParams * ip = ExtraModes_lp(ctx, 84, 6);
        (ip->height = ExtraModes_dp(ctx, 84));
        ViewGroup_addView(col, iv, ip);
        (ExtraModes_menuPicture = NULL);
        }
    }
    if ((J2CList_size(buttons) <= 5)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(buttons); j2c_iNone++) {
            TextView * b = (TextView *)J2CList_get(buttons, j2c_iNone);
            ViewGroup_addView(col, b, ExtraModes_lp(ctx, 320, 12));
        }
        }
    } else {
        {
        LinearLayout * row = NULL;
        for (int32_t i = 0; (i < J2CList_size(buttons)); (i++)) {
            {
            if (((i % 2) == 0)) {
                {
                (row = LinearLayout_new(ctx));
                LinearLayout_setOrientation(row, 0);
                LinearLayout_setGravity(row, Gravity_CENTER_HORIZONTAL);
                ViewGroup_addView(col, row, LayoutParams_newA(-1, -2));
                }
            }
            LayoutParams * bp = ExtraModes_lp(ctx, 205, 10);
            (bp->ml = (bp->mr = ExtraModes_dp(ctx, 5)));
            ViewGroup_addView(row, ((TextView *)(J2CList_get(buttons, i))), bp);
            }
        }
        }
    }
    ViewGroup_addView(sv, col, LayoutParams_newA(-1, -2));
    LayoutParams * fp = LayoutParams_newA(-1, -1);
    ViewGroup_addView(root, sv, fp);
    return root;
}

void ExtraModes_showModeMenu(void) {
    ExtraModes_loadConfig();
    if (!ExtraModes_hasUI()) {
        ExtraModes_reset();
        (ExtraModes_pauseGame = false);
        (ExtraModes_cancelled = false);
        return;
    }
    (ExtraModes_pauseGame = true);
    (ExtraModes_cancelled = false);
    ExtraModes_reset();
    ExtraModes_ui((Runnable *)ExtraModes_anon3_new());
}

/* completo: 0 TODO */
const char * ExtraModes_cameraText(void) {
    int32_t m = Stereo_cameraMode();
    if ((m == 1)) {
        return ExtraModes_tr("Câmera no cenário: traseira", "Camera stage: rear");
    }
    if ((m == 2)) {
        return ExtraModes_tr("Câmera no cenário: frontal", "Camera stage: front");
    }
    return ExtraModes_tr("Câmera no cenário: desligada", "Camera stage: off");
}

/* completo: 0 TODO */
const char * ExtraModes_anchorText(void) {
    int32_t m = Stereo_anchorMode();
    if ((m == 1)) {
        return ExtraModes_tr("Arena no mundo: distante", "World arena: far");
    }
    if ((m == 2)) {
        return ExtraModes_tr("Arena no mundo: média", "World arena: medium");
    }
    if ((m == 3)) {
        return ExtraModes_tr("Arena no mundo: grande", "World arena: large");
    }
    return ExtraModes_tr("Arena no mundo: desligada", "World arena: off");
}

/* completo: 0 TODO */
const char * ExtraModes_vrText(void) {
    int32_t m = Stereo_vrMode();
    if ((m == 1)) {
        return ExtraModes_tr("VR: óculos de celular", "VR: phone headset");
    }
    if ((m == 2)) {
        return ExtraModes_tr("VR: TV 3D (lado a lado)", "VR: 3D TV (side by side)");
    }
    if ((m == 3)) {
        return "VR: OpenXR";
    }
    return ExtraModes_tr("VR: desligado", "VR: off");
}

/* completo: 0 TODO */
void ExtraModes_buildModeMenu(void) {
    Context * ctx = Utility_activ;
    (ExtraModes_backAction = NULL);
    J2CList * b = J2CList_new();
    J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_tr("Arcade / História", "Arcade / Story"), ExtraModes_anon4_new())));
    J2CList_add(b, (void *)(ExtraModes_button(ctx, "Tournament", ExtraModes_anon5_new())));
    J2CList_add(b, (void *)(ExtraModes_button(ctx, "Mission 100", ExtraModes_anon6_new())));
    if ((J2CList_size(ExtraModes_loadEvents()) > 0)) {
        {
        J2CList_add(b, (void *)(ExtraModes_button(ctx, "Events", ExtraModes_anon7_new())));
        }
    }
    ExtraModes_addCameraButtons(ctx, b);
    J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_tr("Voltar", "Back"), ExtraModes_anon8_new())));
    ExtraModes_setContent(ctx, ExtraModes_menuLayout(ctx, ExtraModes_tr("Modos de Jogo", "Game Modes"), b));
}

/* AAAA-MM-DD -> millis locais (Calendar do Java). Antes devolvia sempre 0: todo evento com end= aparecia como expirado. */
/* AAAA-MM-DD -> millis locais (Calendar do Java). Antes devolvia sempre 0: todo evento com end= aparecia como expirado. */
/* AAAA-MM-DD -> millis locais (Calendar do Java). Antes devolvia sempre 0: todo evento com end= aparecia como expirado. */
int64_t ExtraModes_parseDate(const char * v, bool endOfDay) {
    int y = 0, m = 0, d = 0;
    if (v == NULL || v[strspn(v, " ")] == 0) {
        return (endOfDay ? Long_MAX_VALUE : 0);
    }
    if (sscanf(v, " %d - %d - %d", &y, &m, &d) != 3 || m < 1 || m > 12 || d < 1 || d > 31) {
        return (endOfDay ? 0 : Long_MAX_VALUE);   /* data invalida: evento indisponivel */
    }
    struct tm t;
    memset(&t, 0, sizeof t);
    t.tm_year = y - 1900;
    t.tm_mon = m - 1;
    t.tm_mday = d;
    t.tm_hour = endOfDay ? 23 : 0;
    t.tm_min = endOfDay ? 59 : 0;
    t.tm_sec = endOfDay ? 59 : 0;
    t.tm_isdst = -1;
    time_t r = mktime(&t);
    if (r == (time_t)-1) {
        return (endOfDay ? Long_MAX_VALUE : 0);   /* ano fora do alcance do time_t de 32 bits */
    }
    return (int64_t)r * 1000;
}

/* completo: 0 TODO */
bool ExtraModes_charExists(int32_t c) {
    return ((c < touhouflowerstap_totalchars) && j2c_virt_CheckCharctorFiles_2((void *)(GlobalWork_getTCBM(Utility_GetGlobalWork())), Utility_GetGlobalWork(), c));
}

/* completo: 0 TODO */
bool ExtraModes_eventAvailable(Event * e) {
    int64_t now = J2C_millis();
    if ((((now < e->start) || (now > e->end)) || (J2C_ALEN(e->cpu) == 0))) {
        return false;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(e->cpu); j2c_iNone++) {
        int32_t c = e->cpu[j2c_iNone];
        if (((c != (-2)) && (!ExtraModes_charExists(c)))) {
            return false;
        }
    }
    if (((e->player >= 0) && (!ExtraModes_charExists(e->player)))) {
        return false;
    }
    if ((e->back != NULL)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(e->back); j2c_iNone++) {
            int32_t k = e->back[j2c_iNone];
            if (((k >= 0) && (!Utility_checkFile(Utility_activ, J2C_concat(J2C_concat("back", Utility_InttoString(2, k)), ".pac"))))) {
                return false;
            }
        }
        }
    }
    return true;
}

/* completo: 0 TODO */
int32_t * ExtraModes_parseList(const char * v, int32_t * avail) {
    const char * * p = Str_split(v, ",");
    int32_t * r = J2C_NEWARR(int32_t, J2C_ALEN(p));
    for (int32_t i = 0; (i < J2C_ALEN(p)); (i++)) {
        {
        const char * s = Str_trim(p[i]);
        if ((Str_eqIC(s, "r") || Str_eqIC(s, "random"))) {
            (r[i] = (-2));
        } else {
            (r[i] = ExtraModes_toInt(s, (-1)));
        }
        }
    }
    return r;
}

/* parcial: 2 TODO */
J2CList * ExtraModes_loadEvents(void) {
    J2CList * list = J2CList_new();
    Event * cur = NULL;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ExtraModes_readLines("Config/Events.ini")); j2c_iNone++) {
        const char * raw = (const char *)J2CList_get(ExtraModes_readLines("Config/Events.ini"), j2c_iNone);
        {
        const char * l = Str_trim(raw);
        if (ExtraModes_isComment(l)) {
            continue;
        }
        if ((Str_startsWith(l, "[") && Str_endsWith(l, "]"))) {
            {
            if ((cur != NULL)) {
                J2CList_add(list, (void *)(cur));
            }
            (cur = Event_new());
            (cur->id = J2C_strkeep(Str_trim(Str_sub2(l, 1, (Str_len(l) - 1)))));
            (cur->name = J2C_strkeep(cur->id));
            continue;
            }
        }
        if (((cur == NULL) || (Str_indexOfC(l, '=') < 0))) {
            continue;
        }
        const char * k = Str_toLower(Str_trim(Str_sub2(l, 0, Str_indexOfC(l, '='))));
        const char * v = Str_trim(Str_sub(l, (Str_indexOfC(l, '=') + 1)));
        if (Str_eq(k, "name")) {
            (cur->name = J2C_strkeep(v));
        } else if (Str_eq(k, "description")) {
            (cur->desc = J2C_strkeep(v));
        } else if (Str_eq(k, "cpu")) {
            (cur->cpu = ExtraModes_parseList(v, NULL));
        } else if (Str_eq(k, "back")) {
            (cur->back = ExtraModes_parseList(v, NULL));
        } else if (Str_eq(k, "player")) {
            (cur->player = ExtraModes_toInt(v, (-1)));
        } else if (Str_eq(k, "cpulevel")) {
            (cur->cpuLevel = ExtraModes_toInt(v, (-1)));
        } else if (Str_eq(k, "rewardzeni")) {
            (cur->rewardZeni = ExtraModes_toInt(v, 0));
        } else if (Str_eq(k, "repeat")) {
            (cur->repeat = (!Str_eqIC(v, "false")));
        } else if (Str_eq(k, "start")) {
            (cur->start = ExtraModes_parseDate(v, false));
        } else if (Str_eq(k, "end")) {
            (cur->end = ExtraModes_parseDate(v, true));
        }
        }
    }
    if ((cur != NULL)) {
        J2CList_add(list, (void *)(cur));
    }
    return list;
}

/* completo: 0 TODO */
bool ExtraModes_eventDone(const char * id) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ExtraModes_readLines("Config/Events.sav")); j2c_iNone++) {
        const char * l = (const char *)J2CList_get(ExtraModes_readLines("Config/Events.sav"), j2c_iNone);
        if (Str_eq(Str_trim(l), J2C_concat("done:", id))) {
            return true;
        }
    }
    return false;
}

/* Os append() do StringBuilder nao eram traduzidos: Events.sav saia vazio e a recompensa se repetia. */
/* Os append() do StringBuilder nao eram traduzidos: Events.sav saia vazio e a recompensa se repetia. */
/* Os append() do StringBuilder nao eram traduzidos: Events.sav saia vazio e a recompensa se repetia. */
void ExtraModes_markEventDone(const char * id) {
    if (ExtraModes_eventDone(id)) {
        return;
    }
    J2CSB * sb = J2CSB_new();
    J2CList * lines = ExtraModes_readLines("Config/Events.sav");
    for (int32_t i = 0; i < J2CList_size(lines); i++) {
        J2CSB_append(sb, (const char *)J2CList_get(lines, i));
        J2CSB_append(sb, "\n");
    }
    J2CSB_append(sb, "done:");
    J2CSB_append(sb, id);
    J2CSB_append(sb, "\n");
    ExtraModes_writeText("Config/Events.sav", J2CSB_str(sb));
}

/* completo: 0 TODO */
void ExtraModes_buildEventMenu(void) {
    Context * ctx = Utility_activ;
    J2CList * b = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ExtraModes_loadEvents()); j2c_iNone++) {
        Event * e = (Event *)J2CList_get(ExtraModes_loadEvents(), j2c_iNone);
        {
        bool active = ExtraModes_eventAvailable(e);
        bool done = ExtraModes_eventDone(e->id);
        const char * t = J2C_concat((done ? "✔ " : ""), e->name);
        if ((!active)) {
            (t = J2C_concat(t, ExtraModes_tr("  (indisponível)", "  (unavailable)")));
        } else if ((done && (!e->repeat))) {
            (t = J2C_concat(t, ExtraModes_tr("  (concluído)", "  (completed)")));
        }
        TextView * btn = ExtraModes_button(ctx, t, ExtraModes_anon9_new(e));
        if (((!active) || (done && (!e->repeat)))) {
            View_setAlpha(btn, 0.45f);
        }
        J2CList_add(b, (void *)(btn));
        }
    }
    J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_tr("Voltar", "Back"), ExtraModes_anon10_new())));
    (ExtraModes_backAction = ExtraModes_anon11_new());
    ExtraModes_setContent(ctx, ExtraModes_menuLayout(ctx, "Events", b));
}

/* completo: 0 TODO */
void ExtraModes_begin(int32_t player, int32_t diff, int32_t * avail) {
    (ExtraModes_started = true);
    (ExtraModes_cleared = false);
    (ExtraModes_playerChar = player);
    (ExtraModes_difficulty = J2C_maxI(0, J2C_minI(2, diff)));
    if (((avail == NULL) || (J2C_ALEN(avail) == 0))) {
        (avail = J2C_ARRLIT(int32_t, 1, player));
    }
    if ((ExtraModes_mode == ExtraModes_TOURNAMENT)) {
        ExtraModes_buildTournament(avail);
    } else if ((ExtraModes_mode == ExtraModes_MISSION100)) {
        ExtraModes_buildMission(avail);
    } else if ((ExtraModes_mode == ExtraModes_EVENT)) {
        ExtraModes_buildEvent(avail);
    }
}

void ExtraModes_buildTournament(int32_t * avail) {
    int32_t size = ExtraModes_cfgTournamentSize[ExtraModes_difficulty];
    int32_t rounds = 1;
    while ((((1 << rounds) < size) && (rounds < 5))) {
        (rounds++);
    }
    (ExtraModes_tRounds = rounds);
    (ExtraModes_tSize = (1 << rounds));
    J2CList * pool = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(avail); j2c_iNone++) {
        int32_t c = avail[j2c_iNone];
        if ((c != ExtraModes_playerChar)) {
            J2CList_add(pool, J2C_box(c));
        }
    }
    if ((J2CList_size(pool) == 0)) {
        J2CList_add(pool, J2C_box(ExtraModes_playerChar));
    }
    ExtraModes_shuffleList(pool);
    (ExtraModes_slots = J2C_NEWARR(int32_t, ExtraModes_tSize));
    (ExtraModes_playerSlot = ExtraModes_rndInt(ExtraModes_tSize));
    int32_t pi = 0;
    for (int32_t i = 0; (i < ExtraModes_tSize); (i++)) {
        {
        if ((i == ExtraModes_playerSlot)) {
            (ExtraModes_slots[i] = ExtraModes_playerChar);
        } else {
            (ExtraModes_slots[i] = J2C_unboxi(J2CList_get(pool, ((pi++) % J2CList_size(pool)))));
        }
        }
    }
    (ExtraModes_aiWin = J2C_NEWARR2(int32_t *, (rounds + 1), 0));
    (ExtraModes_aiWin[0] = J2C_arrcopyOf(ExtraModes_slots, (int32_t)J2C_ALEN(ExtraModes_slots), sizeof(*(ExtraModes_slots))));   /* slots.clone() (antes TODO = NULL -> crash na chave do torneio) */
    for (int32_t L = 1; (L <= rounds); (L++)) {
        {
        int32_t n = (ExtraModes_tSize >> L);
        (ExtraModes_aiWin[L] = J2C_NEWARR(int32_t, n));
        for (int32_t b = 0; (b < n); (b++)) {
            {
            int32_t a = ExtraModes_aiWin[(L - 1)][(2 * b)];
            int32_t c = ExtraModes_aiWin[(L - 1)][((2 * b) + 1)];
            bool hasPlayer = ((ExtraModes_playerSlot >> L) == b);
            (ExtraModes_aiWin[L][b] = (hasPlayer ? ExtraModes_playerChar : (ExtraModes_rndBool() ? a : c)));
            }
        }
        }
    }
    (ExtraModes_fights = rounds);
    (ExtraModes_opponents = J2C_NEWARR(int32_t, rounds));
    for (int32_t r = 0; (r < rounds); (r++)) {
        (ExtraModes_opponents[r] = ExtraModes_aiWin[r][((ExtraModes_playerSlot >> r) ^ 1)]);
    }
}

void ExtraModes_buildMission(int32_t * avail) {
    (ExtraModes_fights = ExtraModes_cfgMissionFights);
    (ExtraModes_opponents = J2C_NEWARR(int32_t, ExtraModes_fights));
    int32_t prev = (-1);
    for (int32_t i = 0; (i < ExtraModes_fights); (i++)) {
        {
        int32_t c = avail[ExtraModes_rndInt(J2C_ALEN(avail))];
        if ((J2C_ALEN(avail) > 1)) {
            {
            int32_t guard = 0;
            while (((c == prev) && ((guard++) < 20))) {
                (c = avail[ExtraModes_rndInt(J2C_ALEN(avail))]);
            }
            }
        }
        (ExtraModes_opponents[i] = c);
        (prev = c);
        }
    }
}

void ExtraModes_buildEvent(int32_t * avail) {
    Event * e = ExtraModes_currentEvent;
    if ((e == NULL)) {
        {
        (ExtraModes_mode = ExtraModes_NONE);
        return;
        }
    }
    (ExtraModes_fights = J2C_ALEN(e->cpu));
    (ExtraModes_opponents = J2C_NEWARR(int32_t, ExtraModes_fights));
    for (int32_t i = 0; (i < ExtraModes_fights); (i++)) {
        {
        int32_t c = e->cpu[i];
        (ExtraModes_opponents[i] = (((c < 0) || (c >= touhouflowerstap_totalchars)) ? avail[ExtraModes_rndInt(J2C_ALEN(avail))] : c));
        }
    }
    (ExtraModes_backs = e->back);
}

/* completo: 0 TODO */
int32_t ExtraModes_getCpu(int32_t stage) {
    if ((J2C_ALEN(ExtraModes_opponents) == 0)) {
        return (-1);
    }
    return ExtraModes_opponents[J2C_maxI(0, J2C_minI(stage, (J2C_ALEN(ExtraModes_opponents) - 1)))];
}

/* completo: 0 TODO */
int32_t ExtraModes_getBack(int32_t stage) {
    if (((ExtraModes_backs == NULL) || (J2C_ALEN(ExtraModes_backs) == 0))) {
        return (-1);
    }
    int32_t b = ExtraModes_backs[(stage % J2C_ALEN(ExtraModes_backs))];
    return ((b < 0) ? (-1) : b);
}

/* completo: 0 TODO */
int32_t ExtraModes_cpuLevel(int32_t stage, int32_t base) {
    if ((ExtraModes_mode == ExtraModes_EVENT)) {
        return (((ExtraModes_currentEvent != NULL) && (ExtraModes_currentEvent->cpuLevel >= 0)) ? ExtraModes_currentEvent->cpuLevel : base);
    }
    int32_t * lo = J2C_ARRLIT(int32_t, 3, 1, 2, 4);
    int32_t * hi = J2C_ARRLIT(int32_t, 3, 3, 5, 7);
    int32_t span = J2C_maxI(1, (ExtraModes_fights - 1));
    return (lo[ExtraModes_difficulty] + (((hi[ExtraModes_difficulty] - lo[ExtraModes_difficulty]) * J2C_minI(stage, span)) / span));
}

/* completo: 0 TODO */
int32_t ExtraModes_cardLevel(int32_t stage, int32_t base) {
    return ((ExtraModes_mode == ExtraModes_MISSION100) ? (base + (stage / 10)) : base);
}

/* completo: 0 TODO */
int32_t ExtraModes_missionBest(void) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ExtraModes_readLines("Config/Mission100.sav")); j2c_iNone++) {
        const char * l = (const char *)J2CList_get(ExtraModes_readLines("Config/Mission100.sav"), j2c_iNone);
        {
        if (Str_startsWith(l, "Best:")) {
            return ExtraModes_toInt(Str_sub(l, 5), 0);
        }
        }
    }
    return 0;
}

/* completo: 0 TODO */
void ExtraModes_onFightStart(int32_t stage) {
    if (((ExtraModes_mode == ExtraModes_MISSION100) && ((stage + 1) > ExtraModes_missionBest()))) {
        {
        ExtraModes_writeText("Config/Mission100.sav", J2C_concat(J2C_concat("Best:", Str_valueOfI((int32_t)((stage + 1)))), "\n"));
        }
    }
}

/* completo: 0 TODO */
void ExtraModes_onModeCleared(void) {
    if (((ExtraModes_mode == ExtraModes_NONE) || ExtraModes_cleared)) {
        return;
    }
    (ExtraModes_cleared = true);
    if ((ExtraModes_mode == ExtraModes_MISSION100)) {
        {
        ExtraModes_writeText("Config/Mission100.sav", J2C_concat(J2C_concat("Best:", Str_valueOfI((int32_t)(ExtraModes_fights))), "\nCleared:true\n"));
        }
    } else if (((ExtraModes_mode == ExtraModes_EVENT) && (ExtraModes_currentEvent != NULL))) {
        {
        bool first = (!ExtraModes_eventDone(ExtraModes_currentEvent->id));
        ExtraModes_markEventDone(ExtraModes_currentEvent->id);
        if (((first && (ExtraModes_currentEvent->rewardZeni > 0)) && Utility_useZeni())) {
            {
            Utility_loadZeni();
            (TCBManajer_Zeni += ExtraModes_currentEvent->rewardZeni);
            Utility_saveZeni(TCBManajer_Zeni);
            Utility_showToast__1(J2C_concat(J2C_concat("+", Str_valueOfI((int32_t)(ExtraModes_currentEvent->rewardZeni))), " Zeni"));
            }
        }
        }
    }
}

void ExtraModes_showFightCard(int32_t stage) {
    if (!ExtraModes_hasUI()) {
        (ExtraModes_pauseGame = false);
        (ExtraModes_cancelled = false);
        return;
    }
    (ExtraModes_pauseGame = true);
    (ExtraModes_cancelled = false);
    ExtraModes_ui((Runnable *)ExtraModes_anon12_new(stage));
}

/* completo: 0 TODO */
void ExtraModes_buildFightCard(int32_t stage) {
    Context * ctx = Utility_activ;
    (ExtraModes_backAction = NULL);
    FrameLayout * root = ExtraModes_newRoot__0(ctx, ((ExtraModes_mode == ExtraModes_TOURNAMENT) ? "Config/Tournament/bg.png" : ((ExtraModes_mode == ExtraModes_MISSION100) ? "Config/Mission100/bg.png" : "Config/Events/bg.png")));
    LinearLayout * col = LinearLayout_new(ctx);
    LinearLayout_setOrientation(col, 1);
    LinearLayout_setGravity(col, Gravity_CENTER_HORIZONTAL);
    View_setPadding(col, ExtraModes_dp(ctx, 12), ExtraModes_dp(ctx, 8), ExtraModes_dp(ctx, 12), ExtraModes_dp(ctx, 8));
    const char * title = NULL;
    if ((ExtraModes_mode == ExtraModes_TOURNAMENT)) {
        {
        (title = J2C_concat("Tournament - ", ((stage == (ExtraModes_fights - 1)) ? ExtraModes_tr("Final", "Final") : J2C_concat(J2C_concat(J2C_concat(ExtraModes_tr("Rodada ", "Round "), Str_valueOfI((int32_t)((stage + 1)))), "/"), Str_valueOfI((int32_t)(ExtraModes_fights))))));
        }
    } else if ((ExtraModes_mode == ExtraModes_MISSION100)) {
        {
        (title = J2C_concat(J2C_concat(J2C_concat(J2C_concat("Mission 100 - ", ExtraModes_tr("Luta ", "Fight ")), Str_valueOfI((int32_t)((stage + 1)))), "/"), Str_valueOfI((int32_t)(ExtraModes_fights))));
        }
    } else {
        {
        (title = J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(((ExtraModes_currentEvent != NULL) ? ExtraModes_currentEvent->name : "Event"), " - "), ExtraModes_tr("Luta ", "Fight ")), Str_valueOfI((int32_t)((stage + 1)))), "/"), Str_valueOfI((int32_t)(ExtraModes_fights))));
        }
    }
    ViewGroup_addView(col, ExtraModes_label(ctx, title, 20, 0xFFFFD34D, true), ExtraModes_lp(ctx, 0, 0));
    if ((ExtraModes_mode == ExtraModes_TOURNAMENT)) {
        {
        TournamentBracketView * v = TournamentBracketView_new(ctx, ExtraModes_tRounds, ExtraModes_slots, ExtraModes_aiWin, ExtraModes_playerSlot, stage);
        LayoutParams * p = LayoutParams_newW(-1, 0, 1.0f);
        (p->mt = ExtraModes_dp(ctx, 6));
        ViewGroup_addView(col, v, p);
        }
    } else {
        {
        const char * info = NULL;
        if ((ExtraModes_mode == ExtraModes_MISSION100)) {
            {
            (info = J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(ExtraModes_tr("Recorde: luta ", "Best: fight "), Str_valueOfI((int32_t)(ExtraModes_missionBest()))), "\n"), ExtraModes_tr("Sobreviva a ", "Survive ")), Str_valueOfI((int32_t)(ExtraModes_fights))), ExtraModes_tr(" lutas seguidas.", " fights in a row.")));
            }
        } else {
            {
            (info = ((ExtraModes_currentEvent != NULL) ? ExtraModes_currentEvent->desc : ""));
            if (((ExtraModes_currentEvent != NULL) && (ExtraModes_currentEvent->rewardZeni > 0))) {
                (info = J2C_concat(info, J2C_concat(J2C_concat(J2C_concat("\n", ExtraModes_tr("Recompensa: ", "Reward: ")), Str_valueOfI((int32_t)(ExtraModes_currentEvent->rewardZeni))), " Zeni")));
            }
            }
        }
        LayoutParams * p = LayoutParams_newW(-1, 0, 1.0f);
        TextView * tv = ExtraModes_label(ctx, info, 18, 4294967295, false);
        ViewGroup_addView(col, tv, p);
        }
    }
    LinearLayout * row = LinearLayout_new(ctx);
    LinearLayout_setOrientation(row, 0);
    LinearLayout_setGravity(row, Gravity_CENTER);
    TextView * fight = ExtraModes_button(ctx, ExtraModes_tr("Lutar!", "Fight!"), ExtraModes_anon13_new());
    TextView * quit = ExtraModes_button(ctx, ExtraModes_tr("Sair", "Quit"), ExtraModes_anon14_new());
    LayoutParams * bp = LayoutParams_newA(ExtraModes_dp(ctx, 150), -2);
    (bp->ml = ExtraModes_dp(ctx, 8));
    (bp->mr = ExtraModes_dp(ctx, 8));
    ViewGroup_addView(row, quit, bp);
    ViewGroup_addView(row, fight, bp);
    ViewGroup_addView(col, row, ExtraModes_lp(ctx, 0, 6));
    ViewGroup_addView(root, col, LayoutParams_newA(-1, -1));
    ExtraModes_setContent(ctx, root);
}

bool ExtraModes_showIntro(void) {
    if (ExtraModes_cfgIntroShown) {
        return false;
    }
    (ExtraModes_cfgIntroShown = true);
    bool use = false;
    bool once = true;
    const char * music = "";
    (ExtraModes_slides = J2CList_new());
    Slide * cur = NULL;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ExtraModes_readLines("Config/Intro.ini")); j2c_iNone++) {
        const char * raw = (const char *)J2CList_get(ExtraModes_readLines("Config/Intro.ini"), j2c_iNone);
        {
        const char * l = Str_trim(raw);
        if (ExtraModes_isComment(l)) {
            continue;
        }
        if (Str_eqIC(l, "[slide]")) {
            {
            (cur = Slide_new());
            J2CList_add(ExtraModes_slides, (void *)(cur));
            continue;
            }
        }
        if ((Str_indexOfC(l, '=') < 0)) {
            continue;
        }
        const char * k = Str_toLower(Str_trim(Str_sub2(l, 0, Str_indexOfC(l, '='))));
        const char * v = Str_trim(Str_sub(l, (Str_indexOfC(l, '=') + 1)));
        if ((cur == NULL)) {
            {
            if (Str_eq(k, "useintro")) {
                (use = Str_eqIC(v, "true"));
            } else if (Str_eq(k, "once")) {
                (once = (!Str_eqIC(v, "false")));
            } else if (Str_eq(k, "music")) {
                (music = v);
            } else if (Str_eq(k, "character")) {
                (ExtraModes_introCharacter = v);
            } else if (Str_eq(k, "name")) {
                (ExtraModes_introName = v);
            } else if (Str_eq(k, "side")) {
                (ExtraModes_introSide = J2C_strkeep(Str_toLower(v)));
            }
            }
        } else {
            {
            if (Str_eq(k, "image")) {
                (cur->image = v);
            } else if (Str_eq(k, "video")) {
                (cur->video = v);
            } else if (Str_eq(k, "text")) {
                (cur->text = Str_replace(v, "\\n", "\n"));
            } else if (Str_eq(k, "time")) {
                (cur->time = ExtraModes_toInt(v, 0));
            } else if (Str_eq(k, "character")) {
                (cur->character = v);
            } else if (Str_eq(k, "name")) {
                (cur->name = v);
            } else if (Str_eq(k, "side")) {
                (cur->side = Str_toLower(v));
            } else if (Str_eq(k, "target")) {
                {
                const char * * p = Str_split(v, ",");
                if ((J2C_ALEN(p) == 4)) {
                    {
                    /* J2C_REVIEW: try/catch aproximado */
                    (cur->target = J2C_ARRLIT(float, 4, ((float)(strtof((const char *)(Str_trim(p[0])), NULL))), ((float)(strtof((const char *)(Str_trim(p[1])), NULL))), ((float)(strtof((const char *)(Str_trim(p[2])), NULL))), ((float)(strtof((const char *)(Str_trim(p[3])), NULL)))));
                    (cur->tap = true);
                    J2C_TODO("try/catch não traduzido", "Throwable");
                    }
                }
                }
            } else if (Str_eq(k, "action")) {
                (cur->tap = Str_eqIC(v, "tap"));
            }
            }
        }
        }
    }
    if ((((!use) || (!ExtraModes_hasUI())) || (J2CList_size(ExtraModes_slides) == 0))) {
        return false;
    }
    if ((once && File_exists(Utility_getFile("Config/Intro.sav")))) {
        return false;
    }
    if (once) {
        ExtraModes_writeText("Config/Intro.sav", "seen\n");
    }
    (ExtraModes_pauseGame = true);
    (ExtraModes_slideIdx = 0);
    const char * bgm = music;
    ExtraModes_ui((Runnable *)ExtraModes_anon15_new(bgm));
    return true;
}

/* completo: 0 TODO */
void ExtraModes_startIntroMusic(const char * path) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (((path == NULL) || (Str_len(path) == 0))) {
                J2C_ex_pop(&j2c_tf1);
                return;
            }
            File * f = Utility_getFile(path);
            if ((!File_exists(f))) {
                J2C_ex_pop(&j2c_tf1);
                return;
            }
            (ExtraModes_introPlayer = MediaPlayer_new());
            MediaPlayer_setDataSource(ExtraModes_introPlayer, File_getAbsolutePath(f));
            MediaPlayer_setLooping(ExtraModes_introPlayer, true);
            MediaPlayer_prepare(ExtraModes_introPlayer);
            MediaPlayer_start(ExtraModes_introPlayer);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                (ExtraModes_introPlayer = NULL);
            }
        }
    }
}

/* completo: 0 TODO */
void ExtraModes_endIntro(void) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (((ExtraModes_uiHandler != NULL) && (ExtraModes_slideTimer != NULL))) {
                Handler_removeCallbacks(ExtraModes_uiHandler, (Runnable)j2c_tramp_Runnable_run_0, ExtraModes_slideTimer);
            }
            if ((ExtraModes_introPlayer != NULL)) {
                {
                MediaPlayer_stop(ExtraModes_introPlayer);
                MediaPlayer_release(ExtraModes_introPlayer);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
    (ExtraModes_introPlayer = NULL);
    (ExtraModes_slideTimer = NULL);
    (ExtraModes_backAction = NULL);
    ExtraModes_done();
}

/* completo: 0 TODO */
void ExtraModes_nextSlide(void) {
    if (((ExtraModes_uiHandler != NULL) && (ExtraModes_slideTimer != NULL))) {
        Handler_removeCallbacks(ExtraModes_uiHandler, (Runnable)j2c_tramp_Runnable_run_0, ExtraModes_slideTimer);
    }
    (ExtraModes_slideTimer = NULL);
    (ExtraModes_slideIdx++);
    if ((ExtraModes_slideIdx >= J2CList_size(ExtraModes_slides))) {
        ExtraModes_endIntro();
    } else {
        ExtraModes_showSlide();
    }
}

/* parcial: 1 TODO */
void ExtraModes_showSlide(void) {
    Context * ctx = Utility_activ;
    if ((ExtraModes_uiHandler == NULL)) {
        (ExtraModes_uiHandler = Handler_new(Looper_getMainLooper()));
    }
    Slide * s = ((Slide *)(J2CList_get(ExtraModes_slides, ExtraModes_slideIdx)));
    FrameLayout * root = FrameLayout_new();
    View_setBackgroundColor(root, 0xFF020812);
    DisplayMetrics * dm = ap_displayMetrics();
    int32_t sw = dm->widthPixels;
    int32_t sh = dm->heightPixels;
    LayoutParams * full = LayoutParams_newA(-1, -1);
    bool hasVideo = false;
    if ((Str_len(s->video) > 0)) {
        {
        File * vf = Utility_getFile(s->video);
        if (File_exists(vf)) {
            {
            VideoView * vv = VideoView_new();
            VideoView_setVideoPath(vv, File_getAbsolutePath(vf));
            VideoView_setOnCompletionListener(vv, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(ExtraModes_anon16_new()));
            VideoView_setOnErrorListener(vv, (MediaPlayer_ErrorListener)j2c_tramp_MediaPlayer_ErrorListener_onError_3, (void *)(ExtraModes_anon17_new()));
            ViewGroup_addView(root, vv, LayoutParams_newG(-1, -1, Gravity_CENTER));
            VideoView_start(vv);
            (hasVideo = true);
            }
        }
        }
    }
    if (((!hasVideo) && (Str_len(s->image) > 0))) {
        {
        File * f = Utility_getFile(s->image);
        if (File_exists(f)) {
            {
            Bitmap * bmp = BitmapFactory_decodeFile(File_getAbsolutePath(f), NULL);
            if ((bmp != NULL)) {
                {
                ImageView * iv = ImageView_new();
                ImageView_setScaleType(iv, 0);
                ImageView_setImageBitmap(iv, bmp);
                ViewGroup_addView(root, iv, full);
                }
            }
            }
        }
        }
    }
    OnClickListener * advance = ExtraModes_anon18_new();
    if ((!hasVideo)) {
        {
        RectF * hole = NULL;
        if ((s->target != NULL)) {
            {
            (hole = RectF_newv(((s->target[0] / 100.0f) * sw), ((s->target[1] / 100.0f) * sh), (((s->target[0] + s->target[2]) / 100.0f) * sw), (((s->target[1] + s->target[3]) / 100.0f) * sh)));
            }
        }
        TextView * * bubbleRef = J2C_NEWARR(TextView *, 1);
        SpotlightView * spot = SpotlightView_new(ctx, hole, (s->tap && (hole != NULL)), ExtraModes_anon19_new(bubbleRef));
        ViewGroup_addView(root, spot, full);
        const char * side = ((Str_len(s->side) > 0) ? s->side : ExtraModes_introSide);
        bool left = (!Str_eq(side, "right"));
        const char * chPath = ((Str_len(s->character) > 0) ? s->character : ExtraModes_introCharacter);
        int32_t charW = ((int32_t)((sw * 0.28f)));
        bool hasChar = false;
        if ((Str_len(chPath) > 0)) {
            {
            File * cf = Utility_getFile(chPath);
            if (File_exists(cf)) {
                {
                Bitmap * cb = BitmapFactory_decodeFile(File_getAbsolutePath(cf), NULL);
                if ((cb != NULL)) {
                    {
                    ImageView * civ = ImageView_new();
                    ImageView_setScaleType(civ, 1);
                    ImageView_setAdjustViewBounds(civ, true);
                    ImageView_setImageBitmap(civ, cb);
                    LayoutParams * cp = LayoutParams_newG(charW, ((int32_t)((sh * 0.75f))), (Gravity_BOTTOM | (left ? Gravity_LEFT : Gravity_RIGHT)));
                    ViewGroup_addView(root, civ, cp);
                    (hasChar = true);
                    }
                }
                }
            }
            }
        }
        if ((Str_len(s->text) > 0)) {
            {
            const char * nm = ((Str_len(s->name) > 0) ? s->name : ExtraModes_introName);
            TextView * bubble = ExtraModes_label(ctx, J2C_concat(((Str_len(nm) > 0) ? J2C_concat(nm, "\n") : ""), s->text), 17, 0xFF10203A, true);
            TextView_setGravity(bubble, (Gravity_CENTER_VERTICAL | Gravity_LEFT));
            GradientDrawable * g = GradientDrawable_new();
            GradientDrawable_setColor(g, 0xFFFFFFFF);
            GradientDrawable_setStroke(g, ExtraModes_dp(ctx, 3), 0xFF39C6FF);
            GradientDrawable_setCornerRadius(g, ExtraModes_dp(ctx, 14));
            View_setBackground(bubble, g);
            View_setPadding(bubble, ExtraModes_dp(ctx, 14), ExtraModes_dp(ctx, 10), ExtraModes_dp(ctx, 14), ExtraModes_dp(ctx, 10));
            int32_t margin = (hasChar ? (charW + ExtraModes_dp(ctx, 8)) : ExtraModes_dp(ctx, 12));
            bool bottom = ((hole == NULL) || (RectF_centerY(hole) < (sh * 0.5f)));
            LayoutParams * bp = LayoutParams_newG(-2, -2, ((bottom ? Gravity_BOTTOM : Gravity_TOP) | (left ? Gravity_LEFT : Gravity_RIGHT)));
            (bp->ml = (left ? margin : ExtraModes_dp(ctx, 12)));
            (bp->mr = (left ? ExtraModes_dp(ctx, 12) : margin));
            (bp->mt = ExtraModes_dp(ctx, 16));
            (bp->mb = ExtraModes_dp(ctx, 16));
            TextView_setMaxWidth(bubble, ((int32_t)(((sw - margin) - ExtraModes_dp(ctx, 24)))));
            ViewGroup_addView(root, bubble, bp);
            (bubbleRef[0] = bubble);
            }
        }
        TextView * cnt = ExtraModes_label(ctx, J2C_concat(J2C_concat(J2C_concat(Str_valueOfI((int32_t)((ExtraModes_slideIdx + 1))), "/"), Str_valueOfI((int32_t)(J2CList_size(ExtraModes_slides)))), ((s->tap && (hole != NULL)) ? J2C_concat("  ", ExtraModes_tr("(toque na área destacada)", "(tap the highlighted area)")) : "")), 12, 4294967295, false);
        View_setBackgroundColor(cnt, 0x88000000);
        View_setPadding(cnt, ExtraModes_dp(ctx, 10), ExtraModes_dp(ctx, 4), ExtraModes_dp(ctx, 10), ExtraModes_dp(ctx, 4));
        ViewGroup_addView(root, cnt, LayoutParams_newG(-2, -2, (Gravity_TOP | Gravity_LEFT)));
        }
    }
    TextView * skip = ExtraModes_label(ctx, ExtraModes_tr("Pular", "Skip"), 14, 4294967295, true);
    View_setBackgroundColor(skip, 0x88000000);
    View_setPadding(skip, ExtraModes_dp(ctx, 12), ExtraModes_dp(ctx, 6), ExtraModes_dp(ctx, 12), ExtraModes_dp(ctx, 6));
    View_setOnClickListener(skip, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(ExtraModes_anon20_new()));
    ViewGroup_addView(root, skip, LayoutParams_newG(-2, -2, (Gravity_TOP | Gravity_RIGHT)));
    if (hasVideo) {
        View_setOnClickListener(root, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(advance));
    }
    (ExtraModes_backAction = ExtraModes_anon21_new());
    ExtraModes_setContent(ctx, root);
    if (((s->time > 0) && (!hasVideo))) {
        {
        (ExtraModes_slideTimer = ExtraModes_anon22_new());
        Handler_postDelayed(ExtraModes_uiHandler, (Runnable)j2c_tramp_Runnable_run_0, ExtraModes_slideTimer, (int64_t)(s->time));
        }
    }
}

/* completo: 0 TODO */
void ExtraModes_addCameraButtons(Context * ctx, J2CList * b) {
    if ((Stereo_cameraMode() >= 0)) {
        {
        J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_cameraText(), ExtraModes_anon23_new())));
        }
    }
    if ((Stereo_vrMode() >= 0)) {
        {
        J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_vrText(), ExtraModes_anon24_new())));
        }
    }
    if ((Stereo_anchorMode() >= 0)) {
        {
        J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_anchorText(), ExtraModes_anon25_new())));
        }
    }
}

void ExtraModes__clinit(void) {
    ExtraModes_NONE = 0;
    ExtraModes_TOURNAMENT = 1;
    ExtraModes_MISSION100 = 2;
    ExtraModes_EVENT = 3;
    ExtraModes_pauseGame = false;
    ExtraModes_cancelled = false;
    ExtraModes_mode = ExtraModes_NONE;
    ExtraModes_fights = 0;
    ExtraModes_forcedPlayer = (-1);
    ExtraModes_started = false;
    ExtraModes_opponents = J2C_NEWARR(int32_t, 0);
    ExtraModes_backs = NULL;
    ExtraModes_playerChar = (-1);
    ExtraModes_difficulty = 0;
    ExtraModes_cleared = false;
    ExtraModes_currentEvent = NULL;
    ExtraModes_cfgLoaded = false;
    ExtraModes_cfgUse = true;
    ExtraModes_cfgTournamentSize = J2C_ARRLIT(int32_t, 3, 4, 8, 16);
    ExtraModes_cfgMissionFights = 100;
    ExtraModes_cfgIntroShown = false;
    ExtraModes_rnd = NULL;
    ExtraModes_rndState = (uint32_t)time(NULL) * 2654435761u | 1u;
    ExtraModes_backAction = NULL;
    ExtraModes_slides = J2CList_new();
    ExtraModes_slideIdx = 0;
    ExtraModes_slideTimer = NULL;
    ExtraModes_introCharacter = "";
    ExtraModes_introName = "";
    ExtraModes_introSide = "left";
}

