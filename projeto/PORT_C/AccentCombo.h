/* j2c v4: AccentCombo (de BitmapTextRenderer.java) */
#ifndef J2C_ACCENTCOMBO_H
#define J2C_ACCENTCOMBO_H

typedef struct AccentCombo {
    int32_t __cls;
    uint16_t base;
    uint16_t accent;
    float accentOffsetY;
} AccentCombo;


void AccentCombo___init(AccentCombo *self, uint16_t base, uint16_t accent, float offsetY);
AccentCombo *AccentCombo_new(uint16_t base, uint16_t accent, float offsetY);
#endif
