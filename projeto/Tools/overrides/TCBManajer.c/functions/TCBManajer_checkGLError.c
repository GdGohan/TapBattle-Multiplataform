void TCBManajer_checkGLError(TCBManajer *self, GlobalWork * gw, const char * label) {
    int32_t error;
    J2CSB * errors = J2CSB_new();
    while (((error = glGetError()) != 0)) {
        {
        J2CSB_append(J2CSB_append(J2CSB_append(errors, "0x"), Str_hexI(error)), " ");
        Log_e("GL_ERROR", J2C_concat(J2C_concat(label, ": glError 0x"), Str_hexI(error)));
        }
    }
    if ((J2CSB_len(errors) > 0)) {
        {
        Toast_show(Toast_makeText(Utility_activ, J2C_concat(J2C_concat(J2C_concat("GL_ERROR ", label), ": "), J2CSB_str(errors)), 1));
        }
    }
}
