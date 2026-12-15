/* gm_glsl_v120_array_ctor.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #20 array constructors */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_array_ctor", "#20 array constructors")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\nvoid main(){ float k[3]=float[3](0.2,0.5,0.9); gl_FragColor=vec4(k[0],k[1],k[2]*gl_TexCoord[0].x,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
