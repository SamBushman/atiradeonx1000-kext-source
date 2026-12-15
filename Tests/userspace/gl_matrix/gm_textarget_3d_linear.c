/* gm_textarget_3d_linear.c - GL state matrix, category textarget. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_textarget_3d_linear", "none")
    {unsigned char d[4*4*4*4]; int i; GLuint t; for(i=0;i<256;i++) d[i]=(unsigned char)(i*3); glPixelStorei(GL_UNPACK_ALIGNMENT,1); glGenTextures(1,&t); glBindTexture(GL_TEXTURE_3D,t); glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_MIN_FILTER,GL_LINEAR); glTexParameteri(GL_TEXTURE_3D,GL_TEXTURE_MAG_FILTER,GL_LINEAR); glTexImage3D(GL_TEXTURE_3D,0,GL_RGBA8,4,4,4,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_3D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); glBegin(GL_QUADS); glTexCoord3f(0,0,0.3f); glVertex2f(-0.9f,-0.9f); glTexCoord3f(1,0,0.3f); glVertex2f(0.9f,-0.9f); glTexCoord3f(1,1,0.8f); glVertex2f(0.9f,0.9f); glTexCoord3f(0,1,0.8f); glVertex2f(-0.9f,0.9f); glEnd();}
GM_END(0, 0)
