/* j2c v4: MenuStage (de MenuStage.java) */
#ifndef J2C_MENUSTAGE_H
#define J2C_MENUSTAGE_H

typedef struct MenuStage {
    int32_t __cls;
} MenuStage;

extern const char * MenuStage_TAG;
extern int32_t MenuStage_iBackNoS;
extern bool MenuStage_mshow3;
extern Gate * MenuStage_gate;

void MenuStage___init(MenuStage *self);
MenuStage *MenuStage_new(void);
void MenuStage_await(void);
void MenuStage_MBackno(Context * context);
void MenuStage_complete(int32_t stageId);
void MenuStage__clinit(void);
#endif
