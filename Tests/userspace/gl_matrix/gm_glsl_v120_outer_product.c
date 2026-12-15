/* gm_glsl_v120_outer_product.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #22 outerProduct */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_outer_product", "#22 outerProduct")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\nvoid main(){ mat2 m=outerProduct(vec2(1.0,2.0),vec2(0.5,0.25)); gl_FragColor=vec4(m[0][0],m[1][1],m[0][1],1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
