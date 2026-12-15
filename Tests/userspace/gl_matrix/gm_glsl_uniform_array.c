/* gm_glsl_uniform_array.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_uniform_array", "none")
    {GLuint p=gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","uniform float k[4]; void main(){ gl_FragColor=vec4(k[0],k[1],k[2]*gl_TexCoord[0].x,k[3]); }"); GLfloat k[4]={0.2f,0.4f,0.8f,1.0f}; glUniform1fv(glGetUniformLocation(p,"k"),4,k);} gm_glsl_fullquad();
GM_END(0, 0)
