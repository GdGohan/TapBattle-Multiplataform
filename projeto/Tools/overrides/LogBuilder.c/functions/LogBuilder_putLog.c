void LogBuilder_putLog(LogBuilder *self, const char * var1, int8_t var2) {
    if ((!self->cancel)) {
        {
        J2CSB_append(J2CSB_append(J2CSB_append(J2CSB_append(self->detail, var1), " len:"), J2C_TODO("campo de objeto externo", "byte.length")), "\n");
        int32_t var4 = J2C_TODO("campo de objeto externo", "byte.length");
        for (int32_t var3 = 0; (var3 < var4); (++var3)) {
            {
            int8_t var5 = 0;
            J2CSB_append(self->datas, Str_format("%02X", (int64_t)((var5 & 255))));
            }
        }
        }
    }
}
