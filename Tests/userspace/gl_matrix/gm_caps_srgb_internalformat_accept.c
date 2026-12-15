/* gm_caps_srgb_internalformat_accept.c - GL state matrix, category caps. Expected to differ stock vs rebuilt on deviation: #16 sRGB accepted */
#include "gm_common.h"
GM_BEGIN("gm_caps_srgb_internalformat_accept", "#16 sRGB accepted")
    {unsigned char *d=gm_pattern(8,8); GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glGetError(); glTexImage2D(GL_TEXTURE_2D,0,GL_SRGB8_ALPHA8_EXT,8,8,0,GL_RGBA,GL_UNSIGNED_BYTE,d); gm_mix_int((int)glGetError());} gm_dst();
GM_END(0, 0)
