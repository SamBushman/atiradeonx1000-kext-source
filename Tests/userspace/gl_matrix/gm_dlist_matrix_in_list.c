/* gm_dlist_matrix_in_list.c - GL state matrix, category dlist. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_dlist_matrix_in_list", "none")
    {GLuint l=glGenLists(1); glNewList(l,GL_COMPILE); glPushMatrix(); glRotatef(30.0f,0,0,1); glScalef(0.5f,0.5f,1.0f); gm_dst(); glPopMatrix(); glEndList(); glCallList(l); gm_src(0.0f);}
GM_END(0, 0)
