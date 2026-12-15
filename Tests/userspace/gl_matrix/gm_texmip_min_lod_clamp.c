/* gm_texmip_min_lod_clamp.c - GL state matrix, category texmip. Expected to differ stock vs rebuilt on deviation: #139 TEXTURE_MIN_LOD default (-1000) handling */
#include "gm_common.h"
GM_BEGIN("gm_texmip_min_lod_clamp", "#139 TEXTURE_MIN_LOD default (-1000) handling")
    {unsigned char *d=gm_pattern(32,32); GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_GENERATE_MIPMAP,GL_TRUE); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST_MIPMAP_NEAREST); glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MIN_LOD,2.0f); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,32,32,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); gm_texquad(0.0f,1.0f);}
GM_END(0, 0)
