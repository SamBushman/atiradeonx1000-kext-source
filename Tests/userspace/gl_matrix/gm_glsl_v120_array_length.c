/* gm_glsl_v120_array_length.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #20 .length() */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_array_length", "#20 .length()")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\nvoid main(){ float k[4]; k[0]=0.1; k[1]=0.2; k[2]=0.3; k[3]=0.4; gl_FragColor=vec4(float(k.length())*0.2,gl_TexCoord[0].xy,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
