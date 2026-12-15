/* gm_array_vbo.c - GL state matrix, category array. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_array_vbo", "none")
    {GLfloat v[16]={-0.8f,-0.8f,-0.2f,-0.8f,-0.2f,-0.2f,-0.8f,-0.2f,0.2f,0.3f,0.8f,0.5f,0.4f,0.9f,-0.4f,0.7f}; GLuint b; glGenBuffers(1,&b); glBindBuffer(GL_ARRAY_BUFFER,b); glBufferData(GL_ARRAY_BUFFER,sizeof v,v,GL_STATIC_DRAW); glColor3f(0.8f,0.4f,0.2f); glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(2,GL_FLOAT,0,0); glDrawArrays(GL_TRIANGLES,0,6); glBindBuffer(GL_ARRAY_BUFFER,0); glDeleteBuffers(1,&b);}
GM_END(0, 0)
