bool TCBMan_2_newsData(TCBMan_2 *self, GlobalWork * var1, int8_t * var2, int32_t var3) {
    bool var4 = false;
    (TCBManajer_iCharCountSv = 0);
    (self->newsdata = NULL);
    bool var10001;
    const char * * var11;
    /* J2C_REVIEW: try/catch aproximado */
    const char * var9 = Str_fromBytes(var2);
    (var11 = Str_split(var9, "\r\n"));
    (self->newsdata = J2C_NEWARR(NewsData *, J2C_ALEN(var11)));
    J2C_TODO("try/catch não traduzido", "Throwable");
    (var3 = 0);
    while (true) {
        {
        {
        NewsData * var5;
        NewsData * * var10;
        /* J2C_REVIEW: try/catch aproximado */
        if ((var3 >= J2C_ALEN(var11))) {
            {
            break;
            }
        }
        if ((!Str_startsWith(var11[var3], "http"))) {
            {
            goto J2C_BRK_1;
            }
        }
        (var10 = self->newsdata);
        (var5 = NewsData_new(var11[var3]));
        J2C_TODO("try/catch não traduzido", "Throwable");
        (var10[var3] = var5);
        /* J2C_REVIEW: try/catch aproximado */
        (++self->newsDataCount);
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
        J2C_BRK_1:;
        (++var3);
        }
    }
    (var4 = true);
    return var4;
}
