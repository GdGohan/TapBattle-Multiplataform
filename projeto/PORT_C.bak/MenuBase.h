/* j2c v4: MenuBase (de StoryMenuModels.java) */
#ifndef J2C_MENUBASE_H
#define J2C_MENUBASE_H

typedef struct MenuBase {
    int32_t __cls;
    const char * bg;
    const char * frame;
    const char * mouthpack;
    const char * text;
} MenuBase;


void MenuBase___init(MenuBase *self);
MenuBase *MenuBase_new(void);
#endif
