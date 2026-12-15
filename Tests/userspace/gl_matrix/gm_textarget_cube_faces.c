/* gm_textarget_cube_faces.c - GL state matrix, category textarget. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_textarget_cube_faces", "none")
    {GLuint t; int f; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_CUBE_MAP,t); glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_CUBE_MAP,GL_TEXTURE_MAG_FILTER,GL_NEAREST); for(f=0;f<6;f++){ unsigned char d[4*4*4]; int i; for(i=0;i<64;i++) d[i]=(unsigned char)((i&3)==3?255:(f*40+i)); glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X+f,0,GL_RGBA8,4,4,0,GL_RGBA,GL_UNSIGNED_BYTE,d);} glEnable(GL_TEXTURE_CUBE_MAP); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); glBegin(GL_QUADS); glTexCoord3f(-1,0.3f,0.2f); glVertex2f(-0.9f,-0.9f); glTexCoord3f(0.2f,1,0.3f); glVertex2f(0.9f,-0.9f); glTexCoord3f(0.3f,0.2f,-1); glVertex2f(0.9f,0.9f); glTexCoord3f(0.2f,-1,0.3f); glVertex2f(-0.9f,0.9f); glEnd();}
GM_END(0, 0)
