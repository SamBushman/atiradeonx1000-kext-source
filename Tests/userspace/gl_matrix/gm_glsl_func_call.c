/* gm_glsl_func_call.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_func_call", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","float f(float x){ return x*x*0.9; } void main(){ gl_FragColor = vec4(f(gl_TexCoord[0].x), f(gl_TexCoord[0].y), 0.3, 1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
