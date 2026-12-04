/* j2c v4: PortMenu_anon6 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON6_H
#define J2C_PORTMENU_ANON6_H

typedef struct PortMenu_anon6 {
    int32_t __cls;
} PortMenu_anon6;


void PortMenu_anon6___init(PortMenu_anon6 *self);
PortMenu_anon6 *PortMenu_anon6_new(void);
void PortMenu_anon6_onProgressChanged(PortMenu_anon6 *self, SeekBar * bar, int32_t progress, bool fromUser);
void PortMenu_anon6_onStartTrackingTouch(PortMenu_anon6 *self, SeekBar * bar);
void PortMenu_anon6_onStopTrackingTouch(PortMenu_anon6 *self, SeekBar * bar);
#endif
