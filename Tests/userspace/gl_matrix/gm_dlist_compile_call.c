/* gm_dlist_compile_call.c - GL state matrix, category dlist. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_dlist_compile_call", "none")
    {GLuint l=glGenLists(1); glNewList(l,GL_COMPILE); gm_dst(); gm_src(0.0f); glEndList(); glCallList(l);}
GM_END(0, 0)
