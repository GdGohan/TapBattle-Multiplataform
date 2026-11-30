/* j2c v4: ViewHolder (de CharStore.java) */
#ifndef J2C_VIEWHOLDER_H
#define J2C_VIEWHOLDER_H

typedef struct ViewHolder {
    int32_t __cls;
    ImageView * icon;
    TextView * name;
    TextView * status;
} ViewHolder;


void ViewHolder___init(ViewHolder *self);
ViewHolder *ViewHolder_new(void);
#endif
