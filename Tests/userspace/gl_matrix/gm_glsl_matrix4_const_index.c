/* gm_glsl_matrix4_const_index.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #306/#307 (stock reads/overruns; documented result) */
#include "gm_common.h"
GM_BEGIN("gm_glsl_matrix4_const_index", "#306/#307 (stock reads/overruns; documented result)")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","const mat4 M=mat4(0.0,0.0,0.0,0.0, 0.0,0.0,1.0,0.0, 0.0,0.0,0.0,0.0, 0.5,0.0,0.0,0.0); void main(){ gl_FragColor=vec4(M[1][2],M[3][0],gl_TexCoord[0].y,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
