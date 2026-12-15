/* gm_textarget_1d.c - GL state matrix, category textarget. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_textarget_1d", "none")
    {unsigned char d[16*4]; int i; GLuint t; for(i=0;i<64;i++) d[i]=(unsigned char)(i*4); glGenTextures(1,&t); glBindTexture(GL_TEXTURE_1D,t); glTexParameteri(GL_TEXTURE_1D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_1D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage1D(GL_TEXTURE_1D,0,GL_RGBA8,16,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_1D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); glBegin(GL_QUADS); glTexCoord1f(0); glVertex2f(-0.9f,-0.9f); glTexCoord1f(1); glVertex2f(0.9f,-0.9f); glTexCoord1f(1); glVertex2f(0.9f,0.9f); glTexCoord1f(0); glVertex2f(-0.9f,0.9f); glEnd();}
GM_END(0, 0)
