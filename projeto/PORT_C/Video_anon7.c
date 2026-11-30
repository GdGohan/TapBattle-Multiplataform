/* j2c v4: Video_anon7 */
#include "j2c_all.h"

void Video_anon7___init(Video_anon7 *self) {
    if (!self) return;
}

Video_anon7 *Video_anon7_new(Handler * j2c_cap_handler, RelativeLayout * j2c_cap_myLayout2) {
    Video_anon7 *self = (Video_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon7));
    if (!self) return NULL;
    self->__cls = Video_anon7_CLSID;
    self->handler = j2c_cap_handler;
    self->myLayout2 = j2c_cap_myLayout2;
    Video_anon7___init(self);
    return self;
}

/* parcial: 1 TODO */
void Video_anon7_run(Video_anon7 *self) {
    if ((Video_currentIndex < J2CList_size(Video_imageBitmaps))) {
        {
        ImageView_setImageBitmap(Video_imageView, ((Bitmap *)(J2CList_get(Video_imageBitmaps, Video_currentIndex))));
        (Video_currentIndex++);
        Handler_postDelayed(self->handler, (Runnable)Video_anon7_run, self, (int64_t)(Video_FRAME_DELAY));
        }
    } else {
        {
        View_setVisibility(Video_imageView, 4);
        if ((J2C_TODO("API externa sem esse metodo", "RelativeLayout.getVisibility") == 0)) {
            {
            ViewGroup * parent = ((ViewGroup *)(View_getParent(self->myLayout2)));
            if ((parent != NULL)) {
                {
                ViewGroup_removeView(parent, self->myLayout2);
                }
            }
            }
        }
        }
    }
}

