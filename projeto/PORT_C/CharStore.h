/* j2c v4: CharStore (de CharStore.java) */
#ifndef J2C_CHARSTORE_H
#define J2C_CHARSTORE_H

typedef struct CharStore {
    int32_t __cls;
    CatalogEntry * * CHAR_CATALOG;
    CatalogEntry * * CARD_CATALOG;
    CatalogEntry * * ALL_CATALOG;
    ItemdataAdapter * adapter;
    int32_t selectItemIndex;
    TextView * tvZeni;
    Drawable * * tintedDrawable;
} CharStore;

extern bool CharStore_loaded;
extern bool CharStore_pause;

void CharStore___init(CharStore *self);
CharStore *CharStore_new(void);
int32_t CharStore_id(CharStore *self, const char * n);
int32_t CharStore_layout(CharStore *self, const char * n);
int32_t CharStore_drawable(CharStore *self, const char * n);
void CharStore_onPause(CharStore *self);
void CharStore_onResume(CharStore *self);
void CharStore_onCreate(CharStore *self, Bundle * b);
void CharStore_mergeCatalogs(CharStore *self);
void CharStore_updateZeniDisplay(CharStore *self);
void CharStore_ViewSetEvent(CharStore *self);
void CharStore_getAward(CharStore *self);
const char * CharStore_getUtcDate(void);
const char * CharStore_getUtcDateOffline(void);
void CharStore_loadCharacters(CharStore *self);
void CharStore_loadCards(CharStore *self);
ThreePartDrawable * CharStore_cloneThreePart(CharStore *self, ThreePartDrawable * d);
Drawable * CharStore_copyDrawable(CharStore *self, Drawable * drawable, LinearLayout * row);
Drawable * CharStore_tintDrawable(CharStore *self, Drawable * drawable, int32_t color, LinearLayout * row);
int32_t CharStore_getPriceColorSlot(CharStore *self, double price);
int32_t CharStore_getPriceColor(CharStore *self, double price);
J2CList * CharStore_loadDescriptions(CharStore *self);
J2CList * CharStore_loadDescriptions2(CharStore *self);
J2CList * CharStore_loadCharValues(CharStore *self);
J2CList * CharStore_loadCardValues(CharStore *self);
void CharStore_forceUnlock(CharStore *self, CatalogEntry * ce);
void CharStore_unlockCard(CharStore *self, CatalogEntry * ce);
void CharStore_onClick(CharStore *self, View * v);
void CharStore_saveFile(CharStore *self, File * file, const char * str);
int32_t CharStore_dp(CharStore *self, int32_t v);
#endif
