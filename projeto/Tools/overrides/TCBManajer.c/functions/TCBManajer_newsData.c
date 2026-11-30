bool TCBManajer_newsData(TCBManajer *self, GlobalWork * var1, int8_t * var2, int32_t var3) {
    (TCBManajer_iCharCountSv = 0);
    (self->newsdata = NULL);
    bool var4;
    {
    {
    bool var10001;
    const char * * var5;
    /* J2C_REVIEW: try/catch aproximado */
    const char * var9 = J2C_sjisToUtf8(var2, 0, 0x7FFFFFFF);
    (var5 = Str_split(var9, "\r\n"));
    (self->newsdata = J2C_NEWARR(NewsData *, J2C_ALEN(var5)));
    J2C_TODO("try/catch não traduzido", "Throwable");
    (var3 = 0);
    while (true) {
        {
        {
        NewsData * var10;
        NewsData * * var11;
        /* J2C_REVIEW: try/catch aproximado */
        if ((var3 >= J2C_ALEN(var5))) {
            {
            goto J2C_BRK_1;
            }
        }
        if ((!Str_startsWith(var5[var3], "http"))) {
            {
            goto J2C_BRK_3;
            }
        }
        (var11 = self->newsdata);
        (var10 = NewsData_new(var5[var3]));
        J2C_TODO("try/catch não traduzido", "Throwable");
        (var11[var3] = var10);
        /* J2C_REVIEW: try/catch aproximado */
        (++self->newsDataCount);
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
        J2C_BRK_3:;
        (++var3);
        }
    }
    }
    J2C_BRK_2:;
    (var4 = false);
    return var4;
    }
    J2C_BRK_1:;
    (var4 = true);
    return var4;
}
