/* gm_array_compiled_vertex.c - GL state matrix, category array. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_array_compiled_vertex", "none")
    {GLfloat v[6]={-0.8f,-0.8f,0.8f,-0.8f,0.0f,0.8f}; glColor3f(0.8f,0.4f,0.2f); glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(2,GL_FLOAT,0,v); glLockArraysEXT(0,3); glDrawArrays(GL_TRIANGLES,0,3); glUnlockArraysEXT();}
GM_END(0, 0)
