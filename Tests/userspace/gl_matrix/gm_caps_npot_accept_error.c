/* gm_caps_npot_accept_error.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #9 NPOT accepted */
#include "gm_common.h"
GM_BEGIN("gm_caps_npot_accept_error", "#9 NPOT accepted")
    {unsigned char *d=gm_pattern(10,6); GLenum e; GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glGetError(); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,10,6,0,GL_RGBA,GL_UNSIGNED_BYTE,d); e=glGetError(); gm_mix_int((int)e); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glEnable(GL_TEXTURE_2D); gm_texquad(0.0f,1.0f); gm_mix_int((int)glGetError());}
GM_END(0, 0)
