/* ap_gl_rename.h - so nos builds TCB_ES1 (incluido com -include): o jogo tem as proprias funcoes glXxx (gles_core.c), que colidiriam com as do OpenGL do
 * sistema. Aqui elas ganham outro nome; gles_es1.c desfaz a troca para chamar as verdadeiras. */
#ifndef AP_GL_RENAME_H
#define AP_GL_RENAME_H
#if defined(__APPLE__) && defined(__arm__)          /* o SDK do iOS 9 nao conhece clock_gettime: ios3_rt.c tem a dele */
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 6
struct timespec; int clock_gettime(int, struct timespec *);
#endif
#define glActiveTexture tcb_glActiveTexture
#define glAttachShader tcb_glAttachShader
#define glBindTexture tcb_glBindTexture
#define glBlendFunc tcb_glBlendFunc
#define glClear tcb_glClear
#define glClearColor tcb_glClearColor
#define glCompileShader tcb_glCompileShader
#define glCreateProgram tcb_glCreateProgram
#define glCreateShader tcb_glCreateShader
#define glDeleteProgram tcb_glDeleteProgram
#define glDeleteShader tcb_glDeleteShader
#define glDeleteTextures tcb_glDeleteTextures
#define glDisable tcb_glDisable
#define glDisableVertexAttribArray tcb_glDisableVertexAttribArray
#define glDrawArrays tcb_glDrawArrays
#define glDrawElements tcb_glDrawElements
#define glEnable tcb_glEnable
#define glEnableVertexAttribArray tcb_glEnableVertexAttribArray
#define glGenTextures tcb_glGenTextures
#define glGetAttribLocation tcb_glGetAttribLocation
#define glGetError tcb_glGetError
#define glGetIntegerv tcb_glGetIntegerv
#define glGetProgramiv tcb_glGetProgramiv
#define glGetShaderiv tcb_glGetShaderiv
#define glGetUniformLocation tcb_glGetUniformLocation
#define glIsEnabled tcb_glIsEnabled
#define glLinkProgram tcb_glLinkProgram
#define glPixelStorei tcb_glPixelStorei
#define glScissor tcb_glScissor
#define glShaderSource tcb_glShaderSource
#define glTexImage2D tcb_glTexImage2D
#define glTexParameteri tcb_glTexParameteri
#define glUniform1f tcb_glUniform1f
#define glUniform1i tcb_glUniform1i
#define glUniform4f tcb_glUniform4f
#define glUniform4fv tcb_glUniform4fv
#define glUniformMatrix4fv tcb_glUniformMatrix4fv
#define glUseProgram tcb_glUseProgram
#define glVertexAttrib4f tcb_glVertexAttrib4f
#define glVertexAttribPointer tcb_glVertexAttribPointer
#define glViewport tcb_glViewport
#endif
