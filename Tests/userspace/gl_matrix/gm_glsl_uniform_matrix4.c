/* gm_glsl_uniform_matrix4.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_uniform_matrix4", "none")
    {GLuint p=gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","uniform mat4 m; void main(){ gl_FragColor=m*vec4(gl_TexCoord[0].xy,0.5,1.0); }"); GLfloat m[16]={0.5f,0,0,0, 0,0.5f,0,0, 0,0,1,0, 0.1f,0.2f,0,1}; glUniformMatrix4fv(glGetUniformLocation(p,"m"),1,GL_FALSE,m);} gm_glsl_fullquad();
GM_END(0, 0)
