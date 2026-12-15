/* gm_texfmt_lum16.c - GL state matrix, category texfmt. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_texfmt_lum16", "none")
    {static unsigned char d[16*16]; int i; for(i=0;i<256;i++) d[i]=(unsigned char)i; GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_LUMINANCE16,16,16,0,GL_LUMINANCE,GL_UNSIGNED_BYTE,d); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); gm_texquad(0.0f,1.0f);}
GM_END(0, 0)
