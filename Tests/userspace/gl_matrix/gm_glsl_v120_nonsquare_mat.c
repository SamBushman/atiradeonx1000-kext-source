/* gm_glsl_v120_nonsquare_mat.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #15 non-square matrices */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_nonsquare_mat", "#15 non-square matrices")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\nvoid main(){ mat2x3 m=mat2x3(0.1,0.2,0.3,0.4,0.5,0.6); vec3 v=m*vec2(1.0,2.0); gl_FragColor=vec4(v,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
