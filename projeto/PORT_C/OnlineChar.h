/* j2c v4: OnlineChar (de OnlineStoreActivity.java) */
#ifndef J2C_ONLINECHAR_H
#define J2C_ONLINECHAR_H

typedef struct OnlineChar {
    int32_t __cls;
    OnlineStoreActivity *j2c_outer;
    int32_t id;
    bool replace;
    int32_t cropX;
    int32_t cropY;
    int32_t cropSize;
    const char * name;
    const char * description;
    const char * price;
    const char * thumb;
    const char * img1;
    const char * img2;
    const char * img3;
    const char * pac1;
    const char * pac2;
    const char * pac3;
} OnlineChar;


void OnlineChar___init(OnlineChar *self);
OnlineChar *OnlineChar_new(OnlineStoreActivity *j2c_outer);
#endif
