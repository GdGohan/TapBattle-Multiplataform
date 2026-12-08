Typeface * MenuKit_titleFont(void) {
    if ((MenuKit_titleFace == NULL)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (MenuKit_titleFace = Typeface_create(Typeface_DEFAULT_BOLD, Typeface_BOLD | Typeface_ITALIC));
        }
    }
    return MenuKit_titleFace;
}
