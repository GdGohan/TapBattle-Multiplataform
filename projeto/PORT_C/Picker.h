/* j2c v4: Picker (de ListPicker.java) */
#ifndef J2C_PICKER_H
#define J2C_PICKER_H

typedef struct Picker {
    int32_t __cls;
    Context * ctx;
    const char * title;
    J2CList * labels;
    Listener * listener;
    Overlay * overlay;
    HorizontalScrollView * scroller;
    J2CList * chips;
    TextView * confirm;
    int32_t armed;
    bool done;
} Picker;


void Picker___init(Picker *self, Context * ctx, const char * title, J2CList * labels, Listener * listener);
Picker *Picker_new(Context * ctx, const char * title, J2CList * labels, Listener * listener);
bool Picker_show(Picker *self);
void Picker_build(Picker *self, FrameLayout * root);
void Picker_refresh(Picker *self);
void Picker_arm(Picker *self, int32_t index);
void Picker_step(Picker *self, int32_t delta);
void Picker_pick(Picker *self, int32_t index);
void Picker_cancel(Picker *self);
#endif
