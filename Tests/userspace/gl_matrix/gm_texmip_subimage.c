/* gm_texmip_subimage.c - GL state matrix, category texmip. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_texmip_subimage", "none")
    {unsigned char *d=gm_pattern(16,16),*e=gm_pattern(4,4); GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,16,16,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glTexSubImage2D(GL_TEXTURE_2D,0,5,5,4,4,GL_RGBA,GL_UNSIGNED_BYTE,e); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); gm_texquad(0.0f,1.0f);}
GM_END(0, 0)
