/* gm_texenv_texmatrix.c - GL state matrix, category texenv. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_texenv_texmatrix", "none")
    {unsigned char *d=gm_pattern(8,8); GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,8,8,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); glMatrixMode(GL_TEXTURE); glRotatef(30.0f,0,0,1); glScalef(2.0f,2.0f,1.0f); glMatrixMode(GL_MODELVIEW); gm_texquad(0.0f,1.0f);}
GM_END(0, 0)
