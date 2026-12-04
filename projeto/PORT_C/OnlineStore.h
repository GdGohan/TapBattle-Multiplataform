/* j2c v4: OnlineStore (de OnlineStore.java) */
#ifndef J2C_ONLINESTORE_H
#define J2C_ONLINESTORE_H

typedef struct OnlineStore {
    int32_t __cls;
} OnlineStore;

extern const char * OnlineStore_DIR;
extern const char * OnlineStore_DEFAULT_URL;
extern Handler * OnlineStore_netHandler;
extern Runnable * OnlineStore_netPoll;
extern bool OnlineStore_polling;
extern Runnable * OnlineStore_whenSaved;
extern Runnable * OnlineStore_whenFailed;
extern Bitmap * OnlineStore_picture;

void OnlineStore___init(OnlineStore *self);
OnlineStore *OnlineStore_new(void);
void OnlineStore_fetch(const char * url, const char * path, Runnable * saved, Runnable * failed);
void OnlineStore_pollNet(void);
const char * OnlineStore_catalogUrl(void);
void OnlineStore_showCatalog(void);
J2CList * OnlineStore_readCatalog(void);
void OnlineStore_showMods(void);
void OnlineStore_loadPicture(Mod * m);
void OnlineStore_showMod(Mod * m, bool withPicture);
const char * OnlineStore_saleText(Mod * m);
bool OnlineStore_anyFile(int32_t id);
int32_t OnlineStore_installedAs(Mod * m);
int32_t OnlineStore_installTarget(Mod * m);
const char * OnlineStore_pac(Mod * m, int32_t part);
void OnlineStore_install(Mod * m, int32_t target, int32_t part);
void OnlineStore_finishInstall(Mod * m, int32_t target);
void OnlineStore_message(const char * text);
TextView * OnlineStore_backToStore(Context * ctx);
void OnlineStore_leaveOnline(void);
void OnlineStore_page(Context * ctx, const char * title, J2CList * b);
void OnlineStore__clinit(void);
#endif
