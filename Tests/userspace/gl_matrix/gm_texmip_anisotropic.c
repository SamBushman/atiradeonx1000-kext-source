/* gm_texmip_anisotropic.c - GL state matrix, category texmip. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_texmip_anisotropic", "none")
    {unsigned char *d=gm_pattern(32,32); GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_GENERATE_MIPMAP,GL_TRUE); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR); glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MAX_ANISOTROPY_EXT,4.0f); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,32,32,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex3f(-0.9f,-0.9f,0); glTexCoord2f(1,0); glVertex3f(0.9f,-0.9f,0); glTexCoord2f(1,8); glVertex3f(0.9f,0.9f,0); glTexCoord2f(0,8); glVertex3f(-0.9f,0.9f,0); glEnd();}
GM_END(0, 0)
