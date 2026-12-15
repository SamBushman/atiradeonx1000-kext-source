/* gm_texmip_copytexsubimage.c - GL state matrix, category texmip. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_texmip_copytexsubimage", "none")
    {unsigned char *d=gm_pattern(32,32); GLuint t; gm_dst(); glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,32,32,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glCopyTexSubImage2D(GL_TEXTURE_2D,0,4,4,8,8,16,16); glClear(GL_COLOR_BUFFER_BIT); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); gm_texquad(0.0f,1.0f);}
GM_END(0, 0)
