/* gm_array_vbo_subdata.c - GL state matrix, category array. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_array_vbo_subdata", "none")
    {GLfloat v[6]={-0.8f,-0.8f,0.8f,-0.8f,0.0f,0.8f}, w[2]={0.0f,0.0f}; GLuint b; glGenBuffers(1,&b); glBindBuffer(GL_ARRAY_BUFFER,b); glBufferData(GL_ARRAY_BUFFER,sizeof v,v,GL_DYNAMIC_DRAW); glBufferSubData(GL_ARRAY_BUFFER,4*4,sizeof w,w); glColor3f(0.8f,0.4f,0.2f); glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(2,GL_FLOAT,0,0); glDrawArrays(GL_TRIANGLES,0,3); glBindBuffer(GL_ARRAY_BUFFER,0);}
GM_END(0, 0)
