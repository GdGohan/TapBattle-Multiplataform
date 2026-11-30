/* j2c v4: ViewHolder (de ViewHolder.java) */
#ifndef J2C_VIEWHOLDER_2_H
#define J2C_VIEWHOLDER_2_H

typedef struct ViewHolder_2 {
    int32_t __cls;
    ImageView * imageIcon;
    TextView * textviewPrice;
    TextView * textviewText;
} ViewHolder_2;


void ViewHolder_2___init(ViewHolder_2 *self);
ViewHolder_2 *ViewHolder_2_new(void);
#endif
