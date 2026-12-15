/* gm_dlist_state_inside.c - GL state matrix, category dlist. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_dlist_state_inside", "none")
    {GLuint l=glGenLists(1); glNewList(l,GL_COMPILE); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); gm_src(0.0f); glEndList(); gm_dst(); glCallList(l);}
GM_END(0, 0)
