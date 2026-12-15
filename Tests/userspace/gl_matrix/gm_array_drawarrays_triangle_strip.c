/* gm_array_drawarrays_triangle_strip.c - GL state matrix, category array. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_array_drawarrays_triangle_strip", "none")
    {GLfloat v[16]={-0.8f,-0.8f,-0.2f,-0.8f,-0.2f,-0.2f,-0.8f,-0.2f,0.2f,0.3f,0.8f,0.5f,0.4f,0.9f,-0.4f,0.7f}; glPointSize(3.0f); glColor3f(0.8f,0.4f,0.2f); glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(2,GL_FLOAT,0,v); glDrawArrays(GL_TRIANGLE_STRIP,0,8);}
GM_END(0, 0)
