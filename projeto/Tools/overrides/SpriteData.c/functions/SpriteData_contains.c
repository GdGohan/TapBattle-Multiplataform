bool SpriteData_contains(SpriteData *self, J2CList * list, int8_t * data) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        int8_t * b = (int8_t *)J2CList_get(list, j2c_iNone);
        {
        if (J2C_arrEquals(b, data, sizeof(*(b)))) {
            return true;
        }
        }
    }
    return false;
}
