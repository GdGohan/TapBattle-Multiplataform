/* j2c v4: Carousel (de MenuStage.java) */
#ifndef J2C_CAROUSEL_H
#define J2C_CAROUSEL_H

typedef struct Carousel {
    int32_t __cls;
    Context * ctx;
    ImageLoader * loader;
    J2CList * stages;
    File * defaultFile;
    Overlay * overlay;
    Backdrop * backdrop;
    TextView * title;
    TextView * counter;
    TextView * noPreview;
    LinearLayout * dots;
    int32_t index;
    int32_t token;
    bool done;
} Carousel;


void Carousel___init(Carousel *self, Context * ctx);
Carousel *Carousel_new(Context * ctx);
void Carousel_loadStages(Carousel *self);
void Carousel_show(Carousel *self);
void Carousel_build(Carousel *self, FrameLayout * root);
void Carousel_go(Carousel *self, int32_t delta);
void Carousel_choose(Carousel *self);
void Carousel_cancel(Carousel *self);
void Carousel_finish(Carousel *self, int32_t result);
File * Carousel_imageOf(Carousel *self, int32_t i);
void Carousel_showStage(Carousel *self, bool animate);
Drawable * Carousel_fallbackDrawable(Carousel *self);
#endif
