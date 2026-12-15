/* gm_glsl_v120_int_float.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #20 implicit int->float */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_int_float", "#20 implicit int->float")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\nfloat f(float x){ return x*0.5; } void main(){ float a=1; float b=f(1); gl_FragColor=vec4(a*0.5,b,gl_TexCoord[0].y,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
