/* j2c v4: Header (de OnlineStoreIds.java) */
#ifndef J2C_HEADER_H
#define J2C_HEADER_H

typedef struct Header {
    int32_t __cls;
    int32_t number;
    bool replace;
} Header;


void Header___init(Header *self, int32_t number, bool replace);
Header *Header_new(int32_t number, bool replace);
#endif
