void MenuKit_runOnUi(Runnable * r) {
    if ((Looper_myLooper() == Looper_getMainLooper())) {
        j2c_virt_run_0((void *)(r));
    } else {
        Handler_post(MenuKit_ui(), (Runnable)j2c_tramp_Runnable_run_0, r);
    }
}
