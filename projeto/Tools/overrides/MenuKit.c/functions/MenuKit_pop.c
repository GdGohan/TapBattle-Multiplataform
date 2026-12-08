void MenuKit_pop(View * v) {
    j2c_virt_cancel_0((void *)(View_animate(v)));
    ViewAnim_start(ViewAnim_withEndAction(ViewAnim_setDuration(ViewAnim_scaleY(ViewAnim_scaleX(View_animate(v), 1.07f), 1.07f), 80), (Task)j2c_tramp_Task_run_0, (void *)(MenuKit_anon7_new(v))));
}
