/* gm_array_vbo_index.c - GL state matrix, category array. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_array_vbo_index", "none")
    {GLfloat v[16]={-0.8f,-0.8f,-0.2f,-0.8f,-0.2f,-0.2f,-0.8f,-0.2f,0.2f,0.3f,0.8f,0.5f,0.4f,0.9f,-0.4f,0.7f}; GLushort ix[9]={0,1,2,2,3,0,4,5,6}; GLuint b[2]; glGenBuffers(2,b); glBindBuffer(GL_ARRAY_BUFFER,b[0]); glBufferData(GL_ARRAY_BUFFER,sizeof v,v,GL_STATIC_DRAW); glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,b[1]); glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof ix,ix,GL_STATIC_DRAW); glColor3f(0.8f,0.4f,0.2f); glEnableClientState(GL_VERTEX_ARRAY); glVertexPointer(2,GL_FLOAT,0,0); glDrawElements(GL_TRIANGLES,9,GL_UNSIGNED_SHORT,0); glBindBuffer(GL_ARRAY_BUFFER,0); glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);}
GM_END(0, 0)
