/* j2c v4: PortMenu (de PortMenu.java) */
#ifndef J2C_PORTMENU_H
#define J2C_PORTMENU_H

typedef struct PortMenu {
    int32_t __cls;
} PortMenu;

extern TextView * PortMenu_playing;
extern double PortMenu_DAILY_BONUS;
extern int32_t PortMenu_FIRST_CARD;

void PortMenu___init(PortMenu *self);
PortMenu *PortMenu_new(void);
void PortMenu_musicRoom(void);
TextView * PortMenu_song(Context * ctx, const char * name, int32_t number);
void PortMenu_playSong(Context * ctx, const char * name, TextView * item);
void PortMenu_store(void);
TextView * PortMenu_item(Context * ctx, bool card, int32_t id, const char * text, double cost);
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
TextView * PortMenu_backButton(Context * ctx);
void PortMenu_showMenu(Context * ctx, const char * title, J2CList * b);
void PortMenu_leaveMenu(void);
void PortMenu__clinit(void);
#endif
