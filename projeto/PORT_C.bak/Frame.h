/* j2c v4: Frame (de AlphaDecoder.java) */
#ifndef J2C_FRAME_H
#define J2C_FRAME_H

typedef struct Frame {
    int32_t __cls;
    int64_t ptsUs;
    int32_t loop;
    int64_t abs;
    int32_t w;
    int32_t h;
    ByteBuffer * buf;
    bool cached;
} Frame;


void Frame___init(Frame *self);
Frame *Frame_new(void);
#endif
