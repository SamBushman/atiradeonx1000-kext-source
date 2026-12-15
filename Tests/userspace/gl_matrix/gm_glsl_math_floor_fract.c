/* gm_glsl_math_floor_fract.c - GL state matrix, category glsl. Expected to differ stock vs rebuilt on deviation: none */
#include "gm_common.h"
GM_BEGIN("gm_glsl_math_floor_fract", "none")
    gm_prog("void main(){ gl_Position = ftransform(); gl_FrontColor = gl_Color; gl_TexCoord[0] = gl_MultiTexCoord0; }","void main(){ vec2 t=gl_TexCoord[0].xy*3.0; gl_FragColor = vec4(fract(t.x), floor(t.y)/3.0, ceil(t.x)/3.0, 1.0); }"); gm_glsl_fullquad();
GM_END(0, 0)
