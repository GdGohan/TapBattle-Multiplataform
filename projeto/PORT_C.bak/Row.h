/* j2c v4: Row (de MusicMenu.java) */
#ifndef J2C_ROW_H
#define J2C_ROW_H

typedef struct Row {
    int32_t __cls;
    LinearLayout * view;
    TextView * title;
    TextView * sub;
    EqView * eq;
} Row;


void Row___init(Row *self, Context * c);
Row *Row_new(Context * c);
#endif
