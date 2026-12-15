/* gm_dlist_nested.c - GL state matrix, category dlist. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_dlist_nested", "none")
    {GLuint l=glGenLists(2); glNewList(l,GL_COMPILE); gm_dst(); glEndList(); glNewList(l+1,GL_COMPILE); glCallList(l); gm_src(0.0f); glEndList(); glCallList(l+1);}
GM_END(0, 0)
