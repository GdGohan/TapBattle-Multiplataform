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

/* parcial: 1 TODO */
void StoryMode_anon1_anon1_run(StoryMode_anon1_anon1 *self) {
    if (((StoryMode_storyDialog != NULL) && Dialog_isShowing(StoryMode_storyDialog))) {
        {
        Dialog_dismiss(StoryMode_storyDialog);
        }
    }
    (StoryMode_storyDialog = NULL);
    int32_t diff = self->j2c_outer->difficulty;
    StoryRepository_loadMenu();
    CharacterStory * cs = NULL;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (cs = ((CharacterStory *)(J2CMap_get(((J2CMap *)(J2CMap_get(StoryRepository_data, ((const void *)&(int32_t){(int32_t)(self->j2c_outer->charId)})))), ((const void *)&(int32_t){(int32_t)(self->j2c_outer->difficulty)})))));
    if (((cs == NULL) || (cs->menu == NULL))) {
        {
        (cs = ((CharacterStory *)(J2CMap_get(((J2CMap *)(J2CMap_get(StoryRepository_data, ((const void *)&(int32_t){(int32_t)(self->j2c_outer->charId)})))), ((const void *)&(int32_t){(int32_t)(3)})))));
        (diff = 3);
        }
    }
    if (((cs == NULL) || (cs->menu == NULL))) {
        {
        (StoryMode_pauseGame = false);
        return;
        }
    }
    Context * ctx = Utility_activ;
    if ((StoryMode_storyDialog == NULL)) {
        {
        (StoryMode_storyDialog = Dialog_newTheme(ctx, 0));
        FrameLayout * root = FrameLayout_new();
        (StoryMode_imageView = ImageView_new());
        ImageView_setScaleType(StoryMode_imageView, 0);
        ViewGroup_addView(root, StoryMode_imageView, LayoutParams_newA(-1, -1));
        (StoryMode_charFrameImage = ImageView_new());
        ImageView_setScaleType(StoryMode_charFrameImage, 0);
        ViewGroup_addView(root, StoryMode_charFrameImage, LayoutParams_newA(-1, -1));
        (StoryMode_charFrameImage2 = ImageView_new());
        ImageView_setScaleType(StoryMode_charFrameImage2, 0);
        ViewGroup_addView(root, StoryMode_charFrameImage2, LayoutParams_newA(-1, -1));
        (StoryMode_dialogText = TextView_new(ctx));
        TextView_setTextColor(StoryMode_dialogText, 0xFFFFFFFF);
        TextView_setTextSize(StoryMode_dialogText, 18);
        View_setPadding(StoryMode_dialogText, 40, 60, 40, 60);
        TextView_setGravity(StoryMode_dialogText, (Gravity_TOP | Gravity_LEFT));
        LayoutParams * textParams = LayoutParams_newA(-1, -2);
        (textParams->gravity = (Gravity_BOTTOM | Gravity_CENTER_HORIZONTAL));
        ViewGroup_addView(root, StoryMode_dialogText, textParams);
        (StoryMode_carouselView = SagaCarouselView_new(ctx));
        LayoutParams * carouselParams = LayoutParams_newA(-1, StoryMode_dp(250));
        (carouselParams->gravity = (Gravity_CENTER_VERTICAL | Gravity_CENTER_HORIZONTAL));
        ViewGroup_addView(root, StoryMode_carouselView, carouselParams);
        Dialog_setContentView(StoryMode_storyDialog, root);
        StoryMode_installMenuBackHandler(StoryMode_storyDialog);
        }
    }
    StoryMode_setMedia(StoryMode_imageView, J2C_concat("Config/", cs->menu->bg), true);
    if (((cs->menu->frame != NULL) && (!Str_isEmpty(cs->menu->frame)))) {
        {
        StoryMode_setMedia(StoryMode_charFrameImage, J2C_concat("Config/", Str_trim(Str_split(cs->menu->frame, "\\|")[0])), true);
        View_setVisibility(StoryMode_charFrameImage, 0);
        View_setVisibility(StoryMode_charFrameImage2, 0);
        }
    }
    TextView_setText(StoryMode_dialogText, ((cs->menu->text != NULL) ? cs->menu->text : ""));
    if (((cs->menu->mouthpack != NULL) && (!Str_isEmpty(cs->menu->mouthpack)))) {
        {
        TalkingTextPlayer_play(((cs->menu->text != NULL) ? cs->menu->text : ""), J2C_concat("Config/", cs->menu->mouthpack));
        }
    }
    int32_t diff2 = diff;
    SagaCarouselView_setSagas(StoryMode_carouselView, cs->sagas);
    SagaCarouselView_setOnSagaClickListener(StoryMode_carouselView, StoryMode_anon1_anon1_anon1_new(self, diff2));
    if ((!Dialog_isShowing(StoryMode_storyDialog))) {
        Dialog_show(StoryMode_storyDialog);
    }
    StoryMode_applyFullscreenDialog(StoryMode_storyDialog);
    (StoryMode_isVisible = true);
}

