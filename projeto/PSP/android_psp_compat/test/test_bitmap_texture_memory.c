#include "android_psp.h"
#include "gles_backend.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t captured[64];
static int cap_w, cap_h, create_count, destroy_count;
static bool b_init(int w,int h){(void)w;(void)h;return true;}
static void b_void(void){}
static void b_clear(uint32_t c,bool a,bool d){(void)c;(void)a;(void)d;}
static void b_sc(bool e,int x,int y,int w,int h){(void)e;(void)x;(void)y;(void)w;(void)h;}
static void b_bl(bool e,GLenum s,GLenum d){(void)e;(void)s;(void)d;}
static void *b_create(const GLTexImage *img){
  cap_w=img->w; cap_h=img->h; create_count++;
  size_t n=(size_t)img->pw*(size_t)img->ph; if(n>64)n=64;
  memcpy(captured,img->data,n*sizeof(uint32_t));
  return malloc(1);
}
static void b_destroy(void *p){destroy_count++;free(p);}
static void b_bind(void *p,bool l,bool r){(void)p;(void)l;(void)r;}
static void b_draw(GLenum m,const GLVertex*v,int n,bool t){(void)m;(void)v;(void)n;(void)t;}
static const GLBackend backend={b_init,b_void,b_void,b_void,b_clear,b_sc,b_bl,b_create,b_destroy,b_bind,b_draw};
const GLBackend *gles_backend_gu(void){return &backend;}
void ap_unsupported(const char *s){fprintf(stderr,"unsupported: %s\n",s);}
int Log_wf(const char *tag,const char *fmt,...){(void)tag;(void)fmt;return 0;}
void GLMatrix_setIdentityM(float*m,int o){for(int i=0;i<16;i++)m[o+i]=(i%5==0)?1.f:0.f;}
void GLMatrix_multiplyMM(float*r,int ro,const float*a,int ao,const float*b,int bo){(void)r;(void)ro;(void)a;(void)ao;(void)b;(void)bo;}
void GLMatrix_translateM(float*m,int o,float x,float y,float z){(void)m;(void)o;(void)x;(void)y;(void)z;}
void GLMatrix_scaleM(float*m,int o,float x,float y,float z){(void)m;(void)o;(void)x;(void)y;(void)z;}
void GLMatrix_rotateM(float*m,int o,float a,float x,float y,float z){(void)m;(void)o;(void)a;(void)x;(void)y;(void)z;}
void GLMatrix_orthoM(float*m,int o,float l,float r,float b,float t,float n,float f){(void)m;(void)o;(void)l;(void)r;(void)b;(void)t;(void)n;(void)f;}
int main(void){
  g_gl_backend=&backend;
  if(!GLES_init(480,272)) return 1;
  GLuint id=0; glGenTextures(1,&id); glBindTexture(GL_TEXTURE_2D,id);
  /* ARGB: 50%-alpha red must become premultiplied red 128 in ABGR. */
  uint32_t px[4]={0x80FF0000u,0xFF00FF00u,0x000000FFu,0xFFFFFFFFu};
  Bitmap bmp={2,2,Bitmap_Config_ARGB_8888,px,false};
  GLUtils_texImage2D(GL_TEXTURE_2D,0,&bmp,0);
  if(create_count!=1 || cap_w!=2 || cap_h!=2 || captured[0]!=0x80000080u ||
     captured[1]!=0xFF00FF00u || captured[8]!=0x00000000u || captured[9]!=0xFFFFFFFFu){
    fprintf(stderr,"bitmap texture conversion mismatch: count=%d size=%dx%d values=%08x,%08x,%08x,%08x\n",create_count,cap_w,cap_h,captured[0],captured[1],captured[8],captured[9]);
    return 2;
  }
  glDeleteTextures(1,&id);
  GLES_shutdown();
  if(destroy_count!=1) return 3;
  puts("bitmap texture direct-conversion test: PASS");
  return 0;
}
