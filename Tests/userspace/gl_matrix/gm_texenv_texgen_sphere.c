/* gm_texenv_texgen_sphere.c - GL state matrix, category texenv. Expected to differ stock vs rebuilt on deviation: #216 GL_SPHERE_MAP texgen */
#include "gm_common.h"
GM_BEGIN("gm_texenv_texgen_sphere", "#216 GL_SPHERE_MAP texgen")
    {unsigned char *d=gm_pattern(8,8); GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,8,8,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); glTexGeni(GL_S,GL_TEXTURE_GEN_MODE,GL_SPHERE_MAP); glTexGeni(GL_T,GL_TEXTURE_GEN_MODE,GL_SPHERE_MAP); glEnable(GL_TEXTURE_GEN_S); glEnable(GL_TEXTURE_GEN_T); glNormal3f(0.3f,0.4f,0.8f); gm_quad(-0.9f,-0.9f,0.9f,0.9f,1,1,1,1);}
GM_END(0, 0)
