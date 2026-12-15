/* gm_glsl_vertex_displace.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_vertex_displace", "none")
    {const char *vs="uniform float t; void main(){ vec4 p=gl_Vertex; p.y+=sin(p.x*3.0+t)*0.2; gl_Position=gl_ModelViewProjectionMatrix*p; gl_FrontColor=gl_Color; gl_TexCoord[0]=gl_MultiTexCoord0; }"; GLuint p=gm_prog(vs,"void main(){ gl_FragColor=gl_Color; }"); glUniform1f(glGetUniformLocation(p,"t"),1.0f);} gm_glsl_fullquad();
GM_END(0, 0)
