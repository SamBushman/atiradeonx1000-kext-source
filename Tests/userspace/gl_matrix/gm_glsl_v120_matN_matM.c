/* gm_glsl_v120_matN_matM.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #13 matN(matM) */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_matN_matM", "#13 matN(matM)")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\nvoid main(){ mat3 m=mat3(mat4(1.0)); gl_FragColor=vec4(m[0][0],m[1][1],gl_TexCoord[0].x,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
