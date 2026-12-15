/* gm_array_color_array.c - GL state matrix, category array. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_array_color_array", "none")
    {GLfloat v[12]={-0.8f,-0.8f,0.8f,-0.8f,0.0f,0.8f}; GLubyte c[12]={255,0,0,255,0,255,0,255,0,0,255,255}; glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_COLOR_ARRAY); glVertexPointer(2,GL_FLOAT,0,v); glColorPointer(4,GL_UNSIGNED_BYTE,0,c); glDrawArrays(GL_TRIANGLES,0,3);}
GM_END(0, 0)
