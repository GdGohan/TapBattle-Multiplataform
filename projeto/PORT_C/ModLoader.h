/* j2c v4: ModLoader (de ModLoader.java) */
#ifndef J2C_MODLOADER_H
#define J2C_MODLOADER_H

typedef struct ModLoader {
    int32_t __cls;
} ModLoader;

extern File * ModLoader_dir;
extern const char * ModLoader_active;
extern bool ModLoader_chosen;
extern const char * ModLoader_CHOICE_FILE;
extern const char * ModLoader_DEFAULT_ICON;
extern const char * ModLoader_BACKGROUND;
extern J2CList * ModLoader_mods;

void ModLoader___init(ModLoader *self);
ModLoader *ModLoader_new(void);
File * ModLoader_redirect(const char * filename, File * base);
int32_t ModLoader_scan(Context * ctx);
File * ModLoader_dataDir(File * folder);
ModEntry * ModLoader_readMod(Context * ctx, File * folder);
const char * ModLoader_savedChoice(Context * ctx);
void ModLoader_saveChoice(Context * ctx, const char * id);
void ModLoader_activate(Context * ctx, const char * id);
void ModLoader_show(Context * ctx, Runnable * then);
void ModLoader_finish(Runnable * then);
void ModLoader_pick(Context * ctx, ModEntry * m, Runnable * then);
void ModLoader_buildPage(Context * ctx, const char * last, Runnable * then);
int32_t ModLoader_pageWidth(Context * ctx);
LayoutParams * ModLoader_rowParams(Context * ctx);
View * ModLoader_row(Context * ctx, ModEntry * m, bool current, Runnable * action);
Bitmap * ModLoader_loadBitmap(Context * ctx, File * f, int32_t maxPx);
const char * ModLoader_tr(const char * pt, const char * en);
void ModLoader__clinit(void);
#endif
