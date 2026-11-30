/* j2c v4: OnlineStoreActivity (de OnlineStoreActivity.java) */
#ifndef J2C_ONLINESTOREACTIVITY_H
#define J2C_ONLINESTOREACTIVITY_H

typedef struct OnlineStoreActivity {
    int32_t __cls;
    LinearLayout * container;
    ImageButton * btnVoltar;
    J2CList * lista;
    const char * iniContent;
    const char * localStorePath;
    const char * localPath;
} OnlineStoreActivity;

extern bool OnlineStoreActivity_baixando;

void OnlineStoreActivity___init(OnlineStoreActivity *self);
OnlineStoreActivity *OnlineStoreActivity_new(void);
int32_t OnlineStoreActivity_drawable(OnlineStoreActivity *self, const char * n);
void OnlineStoreActivity_onCreate(OnlineStoreActivity *self, Bundle * b);
void OnlineStoreActivity_carregarIni(OnlineStoreActivity *self);
void OnlineStoreActivity_montarLista(OnlineStoreActivity *self);
void OnlineStoreActivity_abrirDialog(OnlineStoreActivity *self, OnlineChar * ch);
ImageView * OnlineStoreActivity_criarImgSlide(OnlineStoreActivity *self, const char * url);
void OnlineStoreActivity_carregarImagem(OnlineStoreActivity *self, const char * url, ImageView * iv);
void OnlineStoreActivity_deleteF(OnlineStoreActivity *self, File * out, DeleteCallback * callback);
void OnlineStoreActivity_salvarThumb(OnlineStoreActivity *self, const char * url, const char * nomeArquivo);
void OnlineStoreActivity_baixarPacotes(OnlineStoreActivity *self, OnlineChar * ch);
int32_t OnlineStoreActivity_proximoIdLivre(OnlineStoreActivity *self);
bool OnlineStoreActivity_charExiste(OnlineStoreActivity *self, int32_t id);
int32_t OnlineStoreActivity_parseIntOr(const char * v, int32_t def);
void OnlineStoreActivity_baixarUm(OnlineStoreActivity *self, const char * url, const char * nomeFinal);
void OnlineStoreActivity_gerarPacDePreview(OnlineStoreActivity *self, OnlineChar * ch, int32_t target);
int32_t OnlineStoreActivity_dp(OnlineStoreActivity *self, int32_t v);
void OnlineStoreActivity_showReplaceFileDialog(OnlineStoreActivity *self, const char * nomeArquivo, Runnable * onConfirm, Runnable * onCancel);
void OnlineStoreActivity__clinit(void);
#endif
