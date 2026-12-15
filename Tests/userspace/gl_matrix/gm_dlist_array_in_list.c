/* gm_dlist_array_in_list.c - GL state matrix, category dlist. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_dlist_array_in_list", "none")
    {GLfloat v[6]={-0.8f,-0.8f,0.8f,-0.8f,0.0f,0.8f}; GLuint l=glGenLists(1); glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(2,GL_FLOAT,0,v); glNewList(l,GL_COMPILE); glColor3f(0.8f,0.4f,0.2f); glDrawArrays(GL_TRIANGLES,0,3); glEndList(); glCallList(l);}
GM_END(0, 0)
