/* gm_glsl_vertex_attrib_varying.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_vertex_attrib_varying", "none")
    {const char *vs="attribute vec4 a; varying vec4 v; void main(){ gl_Position=ftransform(); v=a; }"; GLuint p=gm_prog(vs,"varying vec4 v; void main(){ gl_FragColor=v; }"); GLint l=glGetAttribLocation(p,"a"); glBegin(GL_QUADS); glVertexAttrib4f(l,1,0,0,1); glVertex2f(-0.9f,-0.9f); glVertexAttrib4f(l,0,1,0,1); glVertex2f(0.9f,-0.9f); glVertexAttrib4f(l,0,0,1,1); glVertex2f(0.9f,0.9f); glVertexAttrib4f(l,1,1,0,1); glVertex2f(-0.9f,0.9f); glEnd();}
GM_END(0, 0)
