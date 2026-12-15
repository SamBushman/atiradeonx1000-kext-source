/* gm_array_drawelements_uint.c - GL state matrix, category array. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_array_drawelements_uint", "none")
    {GLfloat v[16]={-0.8f,-0.8f,-0.2f,-0.8f,-0.2f,-0.2f,-0.8f,-0.2f,0.2f,0.3f,0.8f,0.5f,0.4f,0.9f,-0.4f,0.7f}; GLuint ix[9]={0,1,2,2,3,0,4,5,6}; glColor3f(0.8f,0.4f,0.2f); glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(2,GL_FLOAT,0,v); glDrawElements(GL_TRIANGLES,9,GL_UNSIGNED_INT,ix);}
GM_END(0, 0)
