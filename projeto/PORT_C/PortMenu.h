/* j2c v4: PortMenu (de PortMenu.java) */
#ifndef J2C_PORTMENU_H
#define J2C_PORTMENU_H

typedef struct PortMenu {
    int32_t __cls;
} PortMenu;

extern int32_t PortMenu_FILL;
extern int32_t PortMenu_WRAP;
extern int32_t PortMenu_pageId;
extern J2CList * PortMenu_pictures;
extern View * PortMenu_playing;
extern View * PortMenu_room;
extern SeekBar * PortMenu_seek;
extern Handler * PortMenu_seekHandler;
extern Runnable * PortMenu_seekTick;
extern int32_t PortMenu_seekPage;
extern double PortMenu_DAILY_BONUS;
extern int32_t PortMenu_FIRST_CARD;
extern int32_t PortMenu_WINDOW_SLOTS;
extern Bitmap * * PortMenu_windowParts;
extern const char * * PortMenu_WINDOW_FILES;

void PortMenu___init(PortMenu *self);
PortMenu *PortMenu_new(void);
Bitmap * PortMenu_keep(Bitmap * b);
J2CList * PortMenu_newPage(void);
void PortMenu_showPage(Context * ctx, View * content, J2CList * old, Runnable * back);
LayoutParams * PortMenu_box(Context * ctx, int32_t w, int32_t h, int32_t left, int32_t right);
LinearLayout * PortMenu_linear(Context * ctx, bool vertical);
void PortMenu_picture(Context * ctx, View * v, const char * path, int32_t color);
void PortMenu_musicRoom(void);
Button * PortMenu_plainButton(Context * ctx, const char * text, Runnable * action);
void PortMenu_addSong(Context * ctx, LinearLayout * to, int32_t number);
void PortMenu_addSeekBar(Context * ctx, LinearLayout * to);
void PortMenu_playSong(Context * ctx, const char * name, View * item);
void PortMenu_followSong(int32_t page);
void PortMenu_moveSeekBar(void);
void PortMenu_musicList(void);
void PortMenu_leaveMusicList(void);
LinearLayout * PortMenu_shopBar(Context * ctx);
void PortMenu_addBarButton(Context * ctx, LinearLayout * bar, const char * text, int32_t width, Runnable * action);
void PortMenu_store(void);
int32_t PortMenu_priceSlot(double price);
int32_t PortMenu_slotColor(int32_t slot);
Bitmap * PortMenu_windowPart(int32_t slot, int32_t part);
FrameLayout * PortMenu_windowBox(Context * ctx, int32_t slot, View * content, int32_t height);
Bitmap * PortMenu_itemIcon(Context * ctx, const char * path);
void PortMenu_drawLayer(Canvas * c, Bitmap * b, int32_t size);
void PortMenu_addItem(Context * ctx, LinearLayout * list, bool card, int32_t id, const char * text, double cost);
void PortMenu_confirm(Context * ctx, bool card, int32_t id, const char * name, const char * desc, double cost);
bool PortMenu_owned(bool card, int32_t id);
void PortMenu_buy(bool card, int32_t id, double cost);
void PortMenu_addZeni(double v);
const char * PortMenu_today(void);
bool PortMenu_bonusTaken(void);
void PortMenu_takeBonus(void);
const char * PortMenu_line(J2CList * l, int32_t i);
double PortMenu_price(J2CList * l, int32_t i);
const char * PortMenu_zeni(double v);
void PortMenu_leaveMenu(void);
void PortMenu__clinit(void);
#endif
