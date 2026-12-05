/* smoothScrollTo do HorizontalScrollView */
void Picker_anon5_run(Picker_anon5 *self) {
    int32_t target = (View_getLeft(self->chip) - ((View_getWidth(self->j2c_outer->scroller, NULL) - View_getWidth(self->chip, NULL)) / 2));
    ScrollView_smoothScrollTo((View *)self->j2c_outer->scroller, (target > 0) ? target : 0, 0);
}
