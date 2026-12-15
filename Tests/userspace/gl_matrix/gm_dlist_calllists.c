/* gm_dlist_calllists.c - GL state matrix, category dlist. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_dlist_calllists", "none")
    {GLuint l=glGenLists(3); GLubyte ids[3]; glNewList(l,GL_COMPILE); gm_quad(-0.9f,-0.9f,-0.3f,-0.3f,1,0,0,1); glEndList(); glNewList(l+1,GL_COMPILE); gm_quad(-0.2f,-0.2f,0.3f,0.3f,0,1,0,1); glEndList(); glNewList(l+2,GL_COMPILE); gm_quad(0.4f,0.4f,0.9f,0.9f,0,0,1,1); glEndList(); ids[0]=0; ids[1]=1; ids[2]=2; glListBase(l); glCallLists(3,GL_UNSIGNED_BYTE,ids);}
GM_END(0, 0)
