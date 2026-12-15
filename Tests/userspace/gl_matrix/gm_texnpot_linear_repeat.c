/* gm_texnpot_linear_repeat.c - GL state matrix, category texnpot. Expected to differ stock vs rebuilt on deviation: #9 NPOT REPEAT emulation */
#include "gm_common.h"
GM_BEGIN("gm_texnpot_linear_repeat", "#9 NPOT REPEAT emulation")
    {unsigned char *d=gm_pattern(10,6); GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,10,6,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); gm_texquad(0.0f,2.0f);}
GM_END(0, 0)
