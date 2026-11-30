void Graphics2D_InitGL(Graphics2D *self, GlobalWork * gw) {
    if ((self->_program != 0)) {
        {
        glDeleteProgram(self->_program);
        (self->_program = 0);
        }
    }
    int32_t vs = Graphics2D_compileShader(self, GL_VERTEX_SHADER, Graphics2D_VERTEX_SHADER);
    int32_t fs = Graphics2D_compileShader(self, GL_FRAGMENT_SHADER, Graphics2D_FRAGMENT_SHADER);
    GLint stat = 0;
    glGetShaderiv((GLuint)vs, GL_COMPILE_STATUS, &stat);
    glGetShaderiv((GLuint)fs, GL_COMPILE_STATUS, &stat);
    (self->_program = (int32_t)glCreateProgram());
    glAttachShader((GLuint)self->_program, (GLuint)vs);
    glAttachShader((GLuint)self->_program, (GLuint)fs);
    glLinkProgram((GLuint)self->_program);
    glGetProgramiv((GLuint)self->_program, GL_LINK_STATUS, &stat);
    glDeleteShader((GLuint)vs);
    glDeleteShader((GLuint)fs);
    glUseProgram((GLuint)self->_program);
    (self->_aPosition = glGetAttribLocation((GLuint)self->_program, "a_position"));
    (self->_aTexCoord = glGetAttribLocation((GLuint)self->_program, "a_texCoord"));
    (self->_aColor = glGetAttribLocation((GLuint)self->_program, "a_color"));
    (self->_uMvpMatrix = glGetUniformLocation((GLuint)self->_program, "u_mvpMatrix"));
    (self->_uTexture = glGetUniformLocation((GLuint)self->_program, "u_texture"));
    (self->_uGlColor = glGetUniformLocation((GLuint)self->_program, "u_glColor"));
    (self->_uUseTexture = glGetUniformLocation((GLuint)self->_program, "u_useTexture"));
    glUniform1i(self->_uTexture, 0);
    glUniform4f(self->_uGlColor, 1.0f, 1.0f, 1.0f, 1.0f);
    glUniform1f(self->_uUseTexture, 0.0f);
    (self->iGlRed = (self->iGlGreen = (self->iGlBlue = (self->iGlAlpha = 255))));
    (self->iDrawMode = (-1));
    (self->iBindID = (-1));
    (self->iPrimitiveType = (-1));
    (self->iVertexCount = 0);
    (self->iCoordCount = 0);
    (self->iColorCount = 0);
    (self->iIndexCount = 0);
    (self->iIndexPos = 0);
    (self->_matrixStackPtr = 0);
    (self->_pushMatrix = 0);
    GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
    if (((gw != NULL) && (gw->iScreenScalWidth > 0))) {
        {
        float l = (-(gw->iScreenScalWidth / 2.0f));
        float r = (gw->iScreenScalWidth / 2.0f);
        float b = (-(gw->iScreenScalHeight / 2.0f));
        float t = (gw->iScreenScalHeight / 2.0f);
        GLMatrix_orthoM(self->_orthoMatrix, 0, l, r, b, t, -100.0f, 100.0f);
        }
    } else {
        {
        GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
        }
    }
    Graphics2D_uploadMVP(self);
}
