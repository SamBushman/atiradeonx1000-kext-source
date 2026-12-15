/* gm_dlist_compile_only.c - GL state matrix, category dlist. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_dlist_compile_only", "none")
    {GLuint l=glGenLists(1); glNewList(l,GL_COMPILE); gm_dst(); glEndList(); gm_src(0.0f);}
GM_END(0, 0)
