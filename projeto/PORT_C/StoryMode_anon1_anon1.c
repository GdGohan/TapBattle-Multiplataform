/* j2c v4: StoryMode_anon1_anon1 */
#include "j2c_all.h"

void StoryMode_anon1_anon1___init(StoryMode_anon1_anon1 *self) {
    if (!self) return;
}

StoryMode_anon1_anon1 *StoryMode_anon1_anon1_new(StoryMode_anon1 *j2c_outer) {
    StoryMode_anon1_anon1 *self = (StoryMode_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(StoryMode_anon1_anon1));
    if (!self) return NULL;
    self->__cls = StoryMode_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    StoryMode_anon1_anon1___init(self);
    return self;
}

/* parcial: 87 TODO */
void StoryMode_anon1_anon1_run(StoryMode_anon1_anon1 *self) {
    if (((J2C_TODO("campo desconhecido", "storyDialog") != NULL) && J2C_TODO("metodo de objeto sem tipo", "isShowing"))) {
        {
        J2C_TODO("metodo de objeto sem tipo", "dismiss");
        }
    }
    (J2C_TODO("campo desconhecido", "storyDialog") = NULL);
    int32_t diff = self->j2c_outer->difficulty;
    StoryRepository_loadMenu();
    CharacterStory * cs = NULL;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (cs = ((CharacterStory *)(J2CMap_get(((J2CMap *)(J2CMap_get(StoryRepository_data, ((const void *)(self->j2c_outer->charId))))), ((const void *)(self->j2c_outer->difficulty))))));
    if (((cs == NULL) || (cs->menu == NULL))) {
        {
        (cs = ((CharacterStory *)(J2CMap_get(((J2CMap *)(J2CMap_get(StoryRepository_data, ((const void *)(self->j2c_outer->charId))))), ((const void *)(3))))));
        (diff = 3);
        }
    }
    if (((cs == NULL) || (cs->menu == NULL))) {
        {
        (J2C_TODO("campo desconhecido", "pauseGame") = false);
        return;
        }
    }
    Context * ctx = Utility_activ;
    if ((J2C_TODO("campo desconhecido", "storyDialog") == NULL)) {
        {
        (J2C_TODO("campo desconhecido", "storyDialog") = Dialog_newTheme(ctx, J2C_TODO("campo de objeto sem tipo", "Theme_Black_NoTitleBar_Fullscreen")));
        FrameLayout * root = FrameLayout_new();
        (J2C_TODO("campo desconhecido", "imageView") = ImageView_new());
        J2C_TODO("metodo de objeto sem tipo", "setScaleType");
        ViewGroup_addView(root, J2C_TODO("campo desconhecido", "imageView"), J2C_TODO("new de classe externa", "LayoutParams"));
        (J2C_TODO("campo desconhecido", "charFrameImage") = ImageView_new());
        J2C_TODO("metodo de objeto sem tipo", "setScaleType");
        ViewGroup_addView(root, J2C_TODO("campo desconhecido", "charFrameImage"), J2C_TODO("new de classe externa", "LayoutParams"));
        (J2C_TODO("campo desconhecido", "charFrameImage2") = ImageView_new());
        J2C_TODO("metodo de objeto sem tipo", "setScaleType");
        ViewGroup_addView(root, J2C_TODO("campo desconhecido", "charFrameImage2"), J2C_TODO("new de classe externa", "LayoutParams"));
        (J2C_TODO("campo desconhecido", "dialogText") = TextView_new(ctx));
        J2C_TODO("metodo de objeto sem tipo", "setTextColor");
        J2C_TODO("metodo de objeto sem tipo", "setTextSize");
        J2C_TODO("metodo de objeto sem tipo", "setPadding");
        J2C_TODO("metodo de objeto sem tipo", "setGravity");
        LayoutParams * textParams = J2C_TODO("new de classe externa", "LayoutParams");
        (J2C_TODO("campo de objeto externo", "LayoutParams.gravity") = (Gravity_BOTTOM | Gravity_CENTER_HORIZONTAL));
        ViewGroup_addView(root, J2C_TODO("campo desconhecido", "dialogText"), textParams);
        (J2C_TODO("campo desconhecido", "carouselView") = SagaCarouselView_new(ctx));
        LayoutParams * carouselParams = J2C_TODO("new de classe externa", "LayoutParams");
        (J2C_TODO("campo de objeto externo", "LayoutParams.gravity") = (Gravity_CENTER_VERTICAL | Gravity_CENTER_HORIZONTAL));
        ViewGroup_addView(root, J2C_TODO("campo desconhecido", "carouselView"), carouselParams);
        J2C_TODO("metodo de objeto sem tipo", "setContentView");
        StoryMode_installMenuBackHandler(J2C_TODO("campo desconhecido", "storyDialog"));
        }
    }
    StoryMode_setMedia(J2C_TODO("campo desconhecido", "imageView"), J2C_concat("Config/", cs->menu->bg), true);
    if (((cs->menu->frame != NULL) && (!Str_isEmpty(cs->menu->frame)))) {
        {
        StoryMode_setMedia(J2C_TODO("campo desconhecido", "charFrameImage"), J2C_concat("Config/", Str_trim(Str_split(cs->menu->frame, "\\|")[0])), true);
        J2C_TODO("metodo de objeto sem tipo", "setVisibility");
        J2C_TODO("metodo de objeto sem tipo", "setVisibility");
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "setText");
    if (((cs->menu->mouthpack != NULL) && (!Str_isEmpty(cs->menu->mouthpack)))) {
        {
        TalkingTextPlayer_play(((cs->menu->text != NULL) ? cs->menu->text : ""), J2C_concat("Config/", cs->menu->mouthpack));
        }
    }
    int32_t diff2 = diff;
    J2C_TODO("metodo de objeto sem tipo", "setSagas");
    J2C_TODO("metodo de objeto sem tipo", "setOnSagaClickListener");
    if ((!J2C_TODO("metodo de objeto sem tipo", "isShowing"))) {
        J2C_TODO("metodo de objeto sem tipo", "show");
    }
    StoryMode_applyFullscreenDialog(J2C_TODO("campo desconhecido", "storyDialog"));
    (J2C_TODO("campo desconhecido", "isVisible") = true);
}

