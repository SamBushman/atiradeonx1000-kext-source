/* gm_glsl_v120_invariant.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: #21 invariant */
#include "gm_common.h"
GM_BEGIN("gm_glsl_v120_invariant", "#21 invariant")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","#version 120\ninvariant gl_FragColor;\nvoid main(){ gl_FragColor=vec4(0.2,0.6,0.9,1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
