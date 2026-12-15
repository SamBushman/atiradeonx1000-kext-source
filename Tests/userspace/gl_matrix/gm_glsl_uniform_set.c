/* gm_glsl_uniform_set.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_uniform_set", "none")
    {GLuint p=gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","uniform float k; uniform vec3 v; void main(){ gl_FragColor=vec4(k,v.y,v.z*gl_TexCoord[0].x,1.0); }"); glUniform1f(glGetUniformLocation(p,"k"),0.6f); glUniform3f(glGetUniformLocation(p,"v"),0.1f,0.7f,0.9f);} gm_glsl_fullquad();
GM_END(0, 0)
