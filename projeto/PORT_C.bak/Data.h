/* j2c v4: Data (de LoadingOverlay.java) */
#ifndef J2C_DATA_H
#define J2C_DATA_H

typedef struct Data {
    int32_t __cls;
    Movie * movie;
    int32_t dur;
    Bitmap * * frames;
    int32_t * delays;
    int32_t total;
    int32_t w;
    int32_t h;
} Data;


void Data___init(Data *self);
Data *Data_new(void);
#endif
