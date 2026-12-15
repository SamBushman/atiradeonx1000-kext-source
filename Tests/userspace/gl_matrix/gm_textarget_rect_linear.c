/* gm_textarget_rect_linear.c - GL state matrix, category textarget. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_textarget_rect_linear", "none")
    {unsigned char *d=gm_pattern(12,10); GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_RECTANGLE_EXT,t); glTexParameteri(GL_TEXTURE_RECTANGLE_EXT,GL_TEXTURE_MIN_FILTER,GL_LINEAR); glTexParameteri(GL_TEXTURE_RECTANGLE_EXT,GL_TEXTURE_MAG_FILTER,GL_LINEAR); glTexImage2D(GL_TEXTURE_RECTANGLE_EXT,0,GL_RGBA8,12,10,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_RECTANGLE_EXT); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-0.9f,-0.9f); glTexCoord2f(12,0); glVertex2f(0.9f,-0.9f); glTexCoord2f(12,10); glVertex2f(0.9f,0.9f); glTexCoord2f(0,10); glVertex2f(-0.9f,0.9f); glEnd();}
GM_END(0, 0)
