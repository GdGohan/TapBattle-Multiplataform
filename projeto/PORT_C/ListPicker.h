/* j2c v4: ListPicker (de ListPicker.java) */
#ifndef J2C_LISTPICKER_H
#define J2C_LISTPICKER_H

typedef struct ListPicker {
    int32_t __cls;
} ListPicker;


void ListPicker___init(ListPicker *self);
ListPicker *ListPicker_new(void);
bool ListPicker_show(Context * ctx, const char * title, J2CList * labels, Listener * listener);
#endif
