/* gm_glsl_matrix_mul.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_matrix_mul", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ mat3 m=mat3(0.0,1.0,0.0, 1.0,0.0,0.0, 0.0,0.0,1.0); vec3 v=m*vec3(gl_TexCoord[0].xy,0.5); gl_FragColor=vec4(v,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
