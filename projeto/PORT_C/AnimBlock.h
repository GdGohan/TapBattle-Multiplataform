/* j2c v4: AnimBlock (de SprBuilder.java) */
#ifndef J2C_ANIMBLOCK_H
#define J2C_ANIMBLOCK_H

typedef struct AnimBlock {
    int32_t __cls;
    int32_t sourceIndex;
    int32_t start;
    J2CList * frames;
} AnimBlock;


void AnimBlock___init(AnimBlock *self);
AnimBlock *AnimBlock_new(void);
#endif
