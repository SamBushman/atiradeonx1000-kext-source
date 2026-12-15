/* gm_texfmt_depth24.c - GL state matrix, category texfmt. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_texfmt_depth24", "none")
    {static float d[16*16]; int i; for(i=0;i<256;i++) d[i]=i/255.0f; GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_MODE_ARB,GL_NONE); glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT24,16,16,0,GL_DEPTH_COMPONENT,GL_FLOAT,d); glEnable(GL_TEXTURE_2D); glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE); gm_texquad(0.0f,1.0f);}
GM_END(0, 0)
