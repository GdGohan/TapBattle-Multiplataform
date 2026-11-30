/* j2c v4: Ptr (de GL20.java) */
#ifndef J2C_PTR_H
#define J2C_PTR_H

typedef struct Ptr {
    int32_t __cls;
    Buffer * buf;
    int32_t size;
    int32_t type;
    int32_t stride;
} Ptr;


void Ptr___init(Ptr *self);
Ptr *Ptr_new(void);
#endif
