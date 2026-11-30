int8_t * GameData_readPacBytes(GameData *self, const char * str) {
    int8_t * bytes = NULL;
    File * pacFile = AndroidData_getFile(Utility_activ, J2C_concat(str, ".pac"));
    int8_t * marker = Str_getBytes("gdgohan");
    if ((AndroidData_assets && (!File_exists(pacFile)))) {
        (bytes = Utility_getBytes(AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat(str, ".pac"))));
    } else {
        (bytes = Utility_getBytes(FileInputStream_new(pacFile)));
    }
    if (((bytes != NULL) && GameData_startsWith(bytes, marker))) {
        {
        if ((GameData_key1 == NULL)) {
            (GameData_key1 = GameData_hexStringToByteArray("EFC12001DCF7BB72FACBF201"));
        }
        if ((GameData_key2 == NULL)) {
            (GameData_key2 = GameData_hexStringToByteArray("7A7565206D6F64736D6F6473"));
        }
        for (int32_t i3 = 0; (i3 < J2C_ALEN(bytes)); (i3++)) {
            {
            if ((bytes[i3] == 1)) {
                {
                (bytes[i3] = 5);
                }
            } else if ((bytes[i3] == 5)) {
                {
                (bytes[i3] = 1);
                }
            }
            }
        }
        int32_t length = J2C_ALEN(marker);
        int32_t length2 = (J2C_ALEN(bytes) - length);
        int8_t * bArr = J2C_NEWARR(int8_t, length2);
        J2C_arraycopy(bytes, length, bArr, 0, length2, sizeof(*(bArr)));
        GameData_xorInPlace(bArr, GameData_key1);
        GameData_xorInPlace(bArr, GameData_key2);
        J2C_arrfree(bytes);
        (bytes = bArr);
        }
    }
    return bytes;
}
