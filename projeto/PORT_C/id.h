/* j2c v4: id (de R.java) */
#ifndef J2C_ID_H
#define J2C_ID_H

typedef struct id {
    int32_t __cls;
} id;

extern int32_t id_button1;
extern int32_t id_edittext1;
extern int32_t id_imageview1;
extern int32_t id_linear1;
extern int32_t id_linear2;
extern int32_t id_linear3;
extern int32_t id_listview1;
extern int32_t id_spinner1;
extern int32_t id_switch1;
extern int32_t id_textview1;
extern int32_t id_textview2;

void id___init(id *self);
id *id_new(void);
void id__clinit(void);
#endif
