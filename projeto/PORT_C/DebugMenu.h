/* j2c v4: DebugMenu (de DebugMenu.java) */
#ifndef J2C_DEBUGMENU_H
#define J2C_DEBUGMENU_H

typedef struct DebugMenu {
    int32_t __cls;
} DebugMenu;

extern bool DebugMenu_isDialogVisible;
extern AlertDialog * DebugMenu_debugDialog;

void DebugMenu___init(DebugMenu *self);
DebugMenu *DebugMenu_new(void);
void DebugMenu_toggleDebugDialog(void);
void DebugMenu_showDebugDialog(void);
void DebugMenu_hideDebugDialog(void);
void DebugMenu__clinit(void);
#endif
