/* j2c v4: OnlineStoreActivity */
#include "j2c_all.h"

bool OnlineStoreActivity_baixando;
void OnlineStoreActivity___init(OnlineStoreActivity *self) {
    if (!self) return;
}

OnlineStoreActivity *OnlineStoreActivity_new(void) {
    OnlineStoreActivity *self = (OnlineStoreActivity *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_CLSID;
    self->lista = J2CList_new();
    self->iniContent = "";
    OnlineStoreActivity___init(self);
    return self;
}

/* parcial: 3 TODO */
int32_t OnlineStoreActivity_drawable(OnlineStoreActivity *self, const char * n) {
    return J2C_TODO("metodo de objeto sem tipo", "getIdentifier");
}

/* parcial: 41 TODO */
void OnlineStoreActivity_onCreate(OnlineStoreActivity *self, Bundle * b) {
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
    RelativeLayout * root = RelativeLayout_new();
    J2C_TODO("API externa sem esse metodo", "RelativeLayout.setBackgroundResource");
    RelativeLayout * header = RelativeLayout_new();
    LayoutParams * headerParams = J2C_TODO("new de classe externa", "LayoutParams");
    View_setLayoutParams(header, headerParams);
    J2C_TODO("API externa sem esse metodo", "RelativeLayout.setBackgroundResource");
    View_setId(header, View_generateViewId());
    TextView * shopText = TextView_new(self);
    TextView_setText(shopText, "SHOP");
    TextView_setTextColor(shopText, 4294967295);
    TextView_setTextSize(shopText, 16.0f);
    TextView_setGravity(shopText, Gravity_CENTER_VERTICAL);
    LayoutParams * params = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = OnlineStoreActivity_dp(self, 10));
    View_setLayoutParams(shopText, params);
    ViewGroup_addView(header, shopText, NULL);
    ViewGroup_addView(root, header, NULL);
    HorizontalScrollView * hsv = View_new();
    LayoutParams * hsvParams = J2C_TODO("new de classe externa", "LayoutParams");
    LayoutParams_addRule(hsvParams, RelativeLayout_BELOW, J2C_TODO("API externa sem esse metodo", "RelativeLayout.getId"));
    View_setLayoutParams(hsv, hsvParams);
    (self->container = LinearLayout_new(self));
    LinearLayout_setOrientation(self->container, 0);
    LayoutParams * lp = J2C_TODO("new de classe externa", "LayoutParams");
    View_setLayoutParams(self->container, lp);
    ViewGroup_addView(hsv, self->container, NULL);
    Button * btnVoltar = Button_new(self);
    TextView_setText(btnVoltar, "Exit");
    TextView_setTextSize(btnVoltar, 16);
    TextView_setTextColor(btnVoltar, Color_parseColor("#FFFFFFFF", NULL));
    J2C_TODO("API externa sem esse metodo", "Button.setBackgroundResource");
    LayoutParams * lp2 = J2C_TODO("new de classe externa", "LayoutParams");
    LayoutParams_setMargins(lp2, 0, 0, OnlineStoreActivity_dp(self, 10), 0);
    LayoutParams_addRule(lp2, RelativeLayout_ALIGN_PARENT_RIGHT, NULL);
    View_setLayoutParams(btnVoltar, lp2);
    View_setOnClickListener(btnVoltar, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(OnlineStoreActivity_anon1_new(self)));
    ViewGroup_addView(root, hsv, NULL);
    ViewGroup_addView(root, btnVoltar, NULL);
    J2C_TODO("metodo desconhecido", "setContentView");
    (self->localPath = J2C_strkeep(File_getAbsolutePath(AndroidData_getFile(self, ""))));
    (self->localStorePath = J2C_strkeep(J2C_concat(self->localPath, "/Store")));
    OnlineStoreActivity_carregarIni(self);
}

/* completo: 0 TODO */
void OnlineStoreActivity_carregarIni(OnlineStoreActivity *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineStoreActivity_anon2_new(self))));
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
}

/* parcial: 1 TODO */
void OnlineStoreActivity_montarLista(OnlineStoreActivity *self) {
    for (int32_t i = 0; (i < J2CList_size(self->lista)); (i++)) {
        {
        OnlineChar * ch = ((OnlineChar *)(J2CList_get(self->lista, i)));
        LinearLayout * item = LinearLayout_new(self);
        Bitmap * bmpLeft = BitmapFactory_decodeFile(File_getAbsolutePath(File_new2(self->localStorePath, "window9_left.png")), NULL);
        Bitmap * bmpCenter = BitmapFactory_decodeFile(File_getAbsolutePath(File_new2(self->localStorePath, "window9_center.png")), NULL);
        Bitmap * bmpRight = BitmapFactory_decodeFile(File_getAbsolutePath(File_new2(self->localStorePath, "window9_right.png")), NULL);
        View_setBackground(item, ThreePartDrawable_new(bmpLeft, bmpCenter, bmpRight));
        LinearLayout_setOrientation(item, 1);
        View_setPadding(item, OnlineStoreActivity_dp(self, 8), OnlineStoreActivity_dp(self, 8), OnlineStoreActivity_dp(self, 8), OnlineStoreActivity_dp(self, 8));
        ImageView * iv = ImageView_new();
        View_setLayoutParams(iv, J2C_TODO("new de classe externa", "LayoutParams"));
        OnlineStoreActivity_carregarImagem(self, ch->thumb, iv);
        TextView * tv = TextView_new(self);
        TextView_setText(tv, ch->name);
        ViewGroup_addView(item, iv, NULL);
        ViewGroup_addView(item, tv, NULL);
        View_setOnClickListener(item, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(OnlineStoreActivity_anon3_new(self, ch)));
        ViewGroup_addView(self->container, item, NULL);
        }
    }
}

/* parcial: 3 TODO */
void OnlineStoreActivity_abrirDialog(OnlineStoreActivity *self, OnlineChar * ch) {
    Dialog * d = Dialog_new(self);
    J2C_TODO("API externa sem esse metodo", "Dialog.requestWindowFeature");
    LinearLayout * root = LinearLayout_new(self);
    LinearLayout_setOrientation(root, 1);
    Bitmap * bmpLeft = BitmapFactory_decodeFile(File_getAbsolutePath(File_new2(self->localStorePath, "window9_left.png")), NULL);
    Bitmap * bmpCenter = BitmapFactory_decodeFile(File_getAbsolutePath(File_new2(self->localStorePath, "window9_center.png")), NULL);
    Bitmap * bmpRight = BitmapFactory_decodeFile(File_getAbsolutePath(File_new2(self->localStorePath, "window9_right.png")), NULL);
    View_setBackground(root, ThreePartDrawable_new(bmpLeft, bmpCenter, bmpRight));
    HorizontalScrollView * hsv = View_new();
    LinearLayout * slide = LinearLayout_new(self);
    LinearLayout_setOrientation(slide, 0);
    ViewGroup_addView(slide, OnlineStoreActivity_criarImgSlide(self, ch->img1), NULL);
    ViewGroup_addView(slide, OnlineStoreActivity_criarImgSlide(self, ch->img2), NULL);
    ViewGroup_addView(slide, OnlineStoreActivity_criarImgSlide(self, ch->img3), NULL);
    ViewGroup_addView(hsv, slide, NULL);
    Button * btnDown = Button_new(self);
    TextView_setText(btnDown, "Download");
    View_setOnClickListener(btnDown, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(OnlineStoreActivity_anon4_new(self, ch, d)));
    ViewGroup_addView(root, hsv, NULL);
    ViewGroup_addView(root, btnDown, NULL);
    Dialog_setContentView(d, root);
    Dialog_show(d);
}

/* parcial: 1 TODO */
ImageView * OnlineStoreActivity_criarImgSlide(OnlineStoreActivity *self, const char * url) {
    ImageView * iv = ImageView_new();
    LayoutParams * lp = J2C_TODO("new de classe externa", "LayoutParams");
    LayoutParams_setMargins(lp, OnlineStoreActivity_dp(self, 8), OnlineStoreActivity_dp(self, 8), OnlineStoreActivity_dp(self, 8), OnlineStoreActivity_dp(self, 8));
    View_setLayoutParams(iv, lp);
    OnlineStoreActivity_carregarImagem(self, url, iv);
    return iv;
}

/* completo: 0 TODO */
void OnlineStoreActivity_carregarImagem(OnlineStoreActivity *self, const char * url, ImageView * iv) {
    if ((!Str_startsWith(url, "http"))) {
        {
        Bitmap * bmp = BitmapFactory_decodeFile(File_getAbsolutePath(File_new2(self->localStorePath, J2C_concat("Online/", url))), NULL);
        ImageView_setImageBitmap(iv, bmp);
        return;
        }
    }
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineStoreActivity_anon5_new(self, iv, url))));
}

/* completo: 0 TODO */
void OnlineStoreActivity_deleteF(OnlineStoreActivity *self, File * out, DeleteCallback * callback) {
    if ((!File_exists(out))) {
        {
        j2c_virt_onResult_1((void *)(callback), true);
        return;
        }
    }
    OnlineStoreActivity_showReplaceFileDialog(self, File_getName(out), OnlineStoreActivity_anon6_new(self, callback, out), OnlineStoreActivity_anon7_new(self, callback));
}

/* completo: 0 TODO */
void OnlineStoreActivity_salvarThumb(OnlineStoreActivity *self, const char * url, const char * nomeArquivo) {
    if ((!Str_startsWith(url, "http"))) {
        {
        Utility_copyFile(File_new2(self->localStorePath, J2C_concat("Online/", url)), File_new2(self->localStorePath, nomeArquivo));
        return;
        }
    }
    File * out = File_new2(self->localStorePath, nomeArquivo);
    OnlineStoreActivity_deleteF(self, out, OnlineStoreActivity_anon8_new(self, out, url));
}

/* completo: 0 TODO */
void OnlineStoreActivity_baixarPacotes(OnlineStoreActivity *self, OnlineChar * ch) {
    if ((((ch->pac1 == NULL) || (ch->pac2 == NULL)) || (ch->pac3 == NULL))) {
        {
        Utility_showToast__1("Invalid entry: pac1, pac2 and pac3 are required.");
        return;
        }
    }
    if (OnlineStoreActivity_baixando) {
        {
        Utility_showToast__1("A download is already in progress.");
        return;
        }
    }
    (OnlineStoreActivity_baixando = true);
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineStoreActivity_anon9_new(self, ch))));
}

/* parcial: 2 TODO */
int32_t OnlineStoreActivity_proximoIdLivre(OnlineStoreActivity *self) {
    J2CList * nomes = J2CList_new();
    File * * arquivos = File_listFiles(File_new(self->localPath));
    if ((arquivos != NULL)) {
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(arquivos); j2c_iNone++) {
            File * f = arquivos[j2c_iNone];
            J2CList_add(nomes, (void *)(J2C_strkeep(File_getName(f))));
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    const char * * assets = J2C_TODO("metodo de objeto sem tipo", "list");
    if ((assets != NULL)) {
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(assets); j2c_iNone++) {
            const char * a = assets[j2c_iNone];
            J2CList_add(nomes, (void *)(J2C_strkeep(a)));
        }
    }
    int32_t id = OnlineStoreIds_proximoId(nomes);
    while (OnlineStoreActivity_charExiste(self, id)) {
        (id++);
    }
    return id;
}

/* completo: 0 TODO */
bool OnlineStoreActivity_charExiste(OnlineStoreActivity *self, int32_t id) {
    const char * nn = Utility_InttoString(2, id);
    return ((Utility_checkFile(self, J2C_concat(J2C_concat("char", nn), ".pac")) || Utility_checkFile(self, J2C_concat(J2C_concat("chardemo", nn), ".pac"))) || Utility_checkFile(self, J2C_concat(J2C_concat("charf00", nn), ".pac")));
}

/* completo: 0 TODO */
int32_t OnlineStoreActivity_parseIntOr(const char * v, int32_t def) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(v)), (int32_t)(10))));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return def;
            }
        }
    }
}

/* completo: 0 TODO */
void OnlineStoreActivity_baixarUm(OnlineStoreActivity *self, const char * url, const char * nomeFinal) {
    File * out = File_new2(self->localPath, nomeFinal);
    OnlineStoreActivity_deleteF(self, out, OnlineStoreActivity_anon10_new(self, out, url));
}

/* completo: 0 TODO */
void OnlineStoreActivity_gerarPacDePreview(OnlineStoreActivity *self, OnlineChar * ch, int32_t target) {
    const char * str = J2C_concat(J2C_concat("char", Utility_InttoString(2, target)), ".png");
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineStoreActivity_anon11_new(self, ch, str))));
}

/* parcial: 3 TODO */
int32_t OnlineStoreActivity_dp(OnlineStoreActivity *self, int32_t v) {
    return ((int32_t)(((intptr_t)(v) * (intptr_t)(J2C_TODO("campo de objeto sem tipo", "density")))));
}

/* parcial: 1 TODO */
void OnlineStoreActivity_showReplaceFileDialog(OnlineStoreActivity *self, const char * nomeArquivo, Runnable * onConfirm, Runnable * onCancel) {
    J2C_TODO("metodo desconhecido", "runOnUiThread");
}

void OnlineStoreActivity__clinit(void) {
    OnlineStoreActivity_baixando = false;
}

