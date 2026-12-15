/* gm_glsl_v120_transpose.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #22 transpose */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_transpose", "#22 transpose")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\nvoid main(){ mat2 m=mat2(1.0,2.0,3.0,4.0); mat2 t=transpose(m); gl_FragColor=vec4(t[0][1]*0.25,t[1][0]*0.25,0.5,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
