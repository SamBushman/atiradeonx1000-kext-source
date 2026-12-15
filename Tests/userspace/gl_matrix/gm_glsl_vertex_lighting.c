/* gm_glsl_vertex_lighting.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_vertex_lighting", "none")
    {const char *vs="void main(){ vec3 n=normalize(gl_NormalMatrix*gl_Normal); float d=max(dot(n,normalize(gl_LightSource[0].position.xyz)),0.0); gl_FrontColor=vec4(d,d,d,1.0)*gl_FrontMaterial.diffuse; gl_Position=ftransform(); }"; GLfloat p[4]={0,0,1,0}; glLightfv(GL_LIGHT0,GL_POSITION,p); gm_prog(vs,"void main(){ gl_FragColor=gl_Color; }"); glNormal3f(0,0,1);} gm_glsl_fullquad();
GM_END(0, 0)
