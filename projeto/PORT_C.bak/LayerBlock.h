/* j2c v4: LayerBlock (de SprBuilder.java) */
#ifndef J2C_LAYERBLOCK_H
#define J2C_LAYERBLOCK_H

typedef struct LayerBlock {
    int32_t __cls;
    J2CList * anims;
} LayerBlock;


void LayerBlock___init(LayerBlock *self);
LayerBlock *LayerBlock_new(void);
#endif
