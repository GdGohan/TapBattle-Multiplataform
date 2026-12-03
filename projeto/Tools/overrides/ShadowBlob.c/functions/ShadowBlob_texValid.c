/* O port nunca perde o contexto GL; GLES20.glIsTexture nao existe aqui (era um J2C_TODO que dava false), o que recriava a textura da sombra
 * (bitmap 64x32 + textura) TODO quadro: vazamento de ~17 KB/quadro e custo extra. So confere se a textura existe. */
bool ShadowBlob_texValid(void) {
    return (ShadowBlob_tex != NULL) && (AndroidGLTexture_GetImage(ShadowBlob_tex) != 0);
}
