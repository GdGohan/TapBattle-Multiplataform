int32_t Graphics2D_compileShader(Graphics2D *self, int32_t type, const char * source) {
    (void)self;
    GLuint shader = glCreateShader((GLenum)type);
    if (shader != 0) {
        glShaderSource(shader, source);
        glCompileShader(shader);
    }
    return (int32_t)shader;
}
