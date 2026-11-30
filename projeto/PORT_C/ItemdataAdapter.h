/* j2c v4: ItemdataAdapter (de CharStore.java) */
#ifndef J2C_ITEMDATAADAPTER_H
#define J2C_ITEMDATAADAPTER_H

typedef struct ItemdataAdapter {
    int32_t __cls;
    CharStore *j2c_outer;
    LayoutInflater * inflater;
    CatalogEntry * * data;
} ItemdataAdapter;


void ItemdataAdapter___init(ItemdataAdapter *self, Context * ctx, CatalogEntry * * entries);
ItemdataAdapter *ItemdataAdapter_new(CharStore *j2c_outer, Context * ctx, CatalogEntry * * entries);
int32_t ItemdataAdapter_getCount(ItemdataAdapter *self);
void * ItemdataAdapter_getItem(ItemdataAdapter *self, int32_t i);
int64_t ItemdataAdapter_getItemId(ItemdataAdapter *self, int32_t i);
View * ItemdataAdapter_getView(ItemdataAdapter *self, int32_t i, View * view, ViewGroup * vg);
#endif
