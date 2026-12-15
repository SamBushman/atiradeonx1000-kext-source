/* gm_glsl_v120_basic.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #12 #version 120 (stock rejects) */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_basic", "#12 #version 120 (stock rejects)")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\nvoid main(){ gl_FragColor=vec4(gl_TexCoord[0].xy,0.5,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
