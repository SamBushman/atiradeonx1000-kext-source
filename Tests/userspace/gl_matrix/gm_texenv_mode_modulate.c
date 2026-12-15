/* gm_texenv_mode_modulate.c - GL state matrix, category texenv. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_texenv_mode_modulate", "none")
    {unsigned char *d=gm_pattern(8,8); GLfloat ec[4]={0.9f,0.5f,0.1f,1}; GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,8,8,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_2D); glTexEnvfv(GL_TEXTURE_ENV,GL_TEXTURE_ENV_COLOR,ec); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE); glColor4f(0.7f,0.8f,0.9f,0.6f); glBegin(GL_QUADS); glTexCoord2f(0,0); glVertex2f(-0.9f,-0.9f); glTexCoord2f(1,0); glVertex2f(0.9f,-0.9f); glTexCoord2f(1,1); glVertex2f(0.9f,0.9f); glTexCoord2f(0,1); glVertex2f(-0.9f,0.9f); glEnd();}
GM_END(0, 0)
