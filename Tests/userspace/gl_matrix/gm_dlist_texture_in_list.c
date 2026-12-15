/* gm_dlist_texture_in_list.c - GL state matrix, category dlist. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_dlist_texture_in_list", "none")
    {unsigned char *d=gm_pattern(8,8); GLuint t,l=glGenLists(1); glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,8,8,0,GL_RGBA,GL_UNSIGNED_BYTE,d); glNewList(l,GL_COMPILE); glEnable(GL_TEXTURE_2D); gm_texquad(0.0f,1.0f); glEndList(); glCallList(l);}
GM_END(0, 0)
